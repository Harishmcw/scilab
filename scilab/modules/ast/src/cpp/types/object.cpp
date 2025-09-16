/*
 *  Scilab ( https://www.scilab.org/ ) - This file is part of Scilab
 *  Copyright (C) 2025 - Dassault Systèmes S.E. - Antoine ELIAS
 *
 * For more information, see the COPYING file which you should have received
 * along with this program.
 */

#include "object.hxx"
#include "macro.hxx"

extern "C"
{
#include "sciprint.h"
}

namespace types
{

    Object::Object(Classdef* classdef) : def(classdef), parent(nullptr)
    {
        loadClassdef(classdef);
    }

    //copy cstor called by clone
    Object::Object(const Object& obj)
    {
        sciprint("clone obj\n");
        loadClassdef(def);
        for (auto&& prop : obj.getProperties())
        {
            InternalType* old = properties[prop.first];
            old->DecreaseRef();
            old->killMe();

            InternalType* val = prop.second->clone();
            properties[prop.first] = val;
            val->IncreaseRef();
        }
    }

    Object::~Object()
    {
        //sciprint("delete %ls\n", def->getName().data());
        typed_list in;
        optional_list opt;
        typed_list out;
        IncreaseRef();
        callMethod(L"delete", in, opt, 0, out);
        DecreaseRef();
        for (auto&& prop : properties)
        {
            prop.second->DecreaseRef();
            prop.second->killMe();
        }
    }

    bool Object::isLinked(InternalType* obj)
    {
        if (obj->isCallable())
        {
            Callable* c = obj->getAs<Callable>();
            std::wstring n = c->getName();
            if (def->getMethod(n) == c)
            {
                return true;
            }
        }

        if (obj->isMacro())
        {
            InternalType* pIT = obj->getAs<Macro>()->getParent();
            return pIT == this;
        }

        return false;
    }

    void Object::loadClassdef(Classdef* def, int level)
    {
        for (auto&& prop : def->getProperties())
        {
            if (std::get<0>(prop.second).isStatic == false)
            {
                // remove previous instance from superclass
                if (properties.find(prop.first) != properties.end())
                {
                    properties[prop.first]->DecreaseRef();
                    properties[prop.first]->killMe();
                }

                properties[prop.first] = def->instantiateProperty(prop.first, std::get<0>(prop.second));
                properties[prop.first]->IncreaseRef();
            }
        }
    }

bool Object::invoke(typed_list& in, optional_list& /*opt*/, int /*_iRetCount*/, typed_list& out, const ast::Exp& /*e*/)
{
    return true;
}

bool Object::extract(const std::wstring& name, InternalType*& out)
{
    Classdef* ref = def;
    AccessModifier access;

    if (scope.size() > 0)
    {
        auto methods = def->getMethods();
        if (methods.find(scope.top()) != methods.end())
        {
            ref = std::get<1>(methods[scope.top()]);
        }
    }


    if (ref->getAccessProperty(name, access))
    {
        if (access == AccessModifier::PUBLIC || (scope.size() > 0 && access != AccessModifier::NONE))
        {
            out = getProperty(name);
            //static
            /* 
            if (out == nullptr)
            {
                out = def->getStatic(name);
            }
            */
            return true;
        }
        else
        {
            wchar_t szError[128];
            os_swprintf(szError, 128, _W("Wrong extraction: property '%ls' is not accessible.\n").c_str(), name.data());
            throw ast::InternalError(szError);
        }
    }

    if (ref->getAccessMethod(name, access))
    {
        if (access == AccessModifier::PUBLIC || (scope.size() > 0 && access != AccessModifier::NONE))
        {
            out = def->getMethod(name);
            if (out->isMacro())
            {
                out->getAs<Macro>()->setParent(this);
            }

            return true;
        }
        else
        {
            wchar_t szError[128];
            os_swprintf(szError, 128, _W("Wrong extraction: method '%ls' is not accessible.\n").c_str(), name.data());
            throw ast::InternalError(szError);
        }
    }

    return false;
}

Object* Object::insert(typed_list* _pArgs, InternalType* _pSource)
{
    return insert(_pArgs, _pSource, nullptr);
}
 
Object* Object::insert(typed_list* _pArgs, InternalType* _pSource, Object* ref)
{
    // update of property
    if (_pArgs->size() == 1 && (*_pArgs)[0]->isString())
    {
        std::wstring field((*_pArgs)[0]->getAs<String>()->get(0));
        AccessModifier access;
        if (def->getAccessProperty(field, access))
        {

            if (access == AccessModifier::PUBLIC || 
                (symbol::Context::getInstance()->getCurrentObject() == this && access != AccessModifier::NONE) ||
                (ref != nullptr && symbol::Context::getInstance()->getCurrentObject() == ref && access != AccessModifier::PRIVATE))
            {
                if (properties.find(field) != properties.end())
                {
                    InternalType* old = properties[field];
                    old->DecreaseRef();
                    old->killMe();

                    properties[field] = _pSource;
                    _pSource->IncreaseRef();
                    return this;
                }
                else
                {
                    //static
                    /*
                    if (def->setStatic(field, _pSource))
                    {
                        return this;
                    }
                    */
                }

                wchar_t szError[128];
                os_swprintf(szError, 128, _W("Wrong insertion: property '%ls' does not exist.\n").c_str(), field.data());
                throw ast::InternalError(szError);
            }
            else
            {
                wchar_t szError[128];
                os_swprintf(szError, 128, _W("Wrong insertion: property '%ls' is not accessible.\n").c_str(), field.data());
                throw ast::InternalError(szError);
            }
        }
        else
        {
            wchar_t szError[128];
            os_swprintf(szError, 128, _W("Wrong insertion: property '%ls' does not exist.\n").c_str(), field.data());
            throw ast::InternalError(szError);
        }
    }

    //insertion
    //obj(1,2) = 42
    if (hasMethod(L"insert"))
    {
        typed_list in;
        optional_list opt;
        typed_list out;

        for (auto&& p : *_pArgs)
        {
            in.push_back(p);
            p->IncreaseRef();
        }

        in.push_back(_pSource);
        _pSource->IncreaseRef();

        Function::ReturnValue ret = callMethod(L"insert", in, opt, 0, out);
        for (auto&& p : *_pArgs)
        {
            p->DecreaseRef();
        }

        _pSource->DecreaseRef();

        return this;
    }

    wchar_t szError[bsiz];
    os_swprintf(szError, bsiz, _W("Wrong insertion: method '%ls' does not exist.\n").c_str(), L"insert");
    throw ast::InternalError(szError);
}

Function::ReturnValue Object::callConstructor(typed_list& in, optional_list& opt, int _iRetCount, typed_list& out)
{
    /*
    for (auto&& s : def->getSuperclass())
    {
        if (callSuperclassContructor(std::get<1>(s), in, opt, _iRetCount, out) == Function::Error)
        {
            return Function::Error;
        }
    }
    */

    OBJ_ATTR attr = def->getConstructor();
    if (attr.callable == nullptr)
    {
        return Function::OK_NoResult;
    }

    if (attr.access != AccessModifier::PUBLIC)
    {
        InternalType* obj = symbol::Context::getInstance()->getCurrentObject();
        if (obj == nullptr)
        {
            if (attr.access != AccessModifier::PUBLIC)
            {
                wchar_t szError[128];
                os_swprintf(szError, 128, _W("Constructor of \'%ls\' is not accessible.\n").c_str(), def->getName().data());
                throw ast::InternalError(szError);
            }
        }
        else
        {
        }
    }

    Function::ReturnValue ret = callMethod(attr.callable, in, opt, _iRetCount, out);
    return ret == Function::Error ? ret : Function::OK;
}

Function::ReturnValue Object::callSuperclassContructor(Classdef* super, typed_list & in, optional_list& opt, int _iRetCount, typed_list& out)
{
    /*
    for (auto&& s : super->getSuperclass())
    {
        callSuperclassContructor(std::get<1>(s), in, opt, _iRetCount, out);
    }
    */

    OBJ_ATTR attr = super->getConstructor();
    if (attr.callable == nullptr)
    {
        return Function::OK_NoResult;
    }

    if (scope.size() == 0 || scope.top() == L"" || scope.top() == def->getName())
    {
        if (attr.access == AccessModifier::PRIVATE || attr.access == AccessModifier::NONE)
        {
            wchar_t szError[128];
            os_swprintf(szError, 128, _W("Constructor of \'%ls\' is not accessible.\n").c_str(), super->getName().data());
            throw ast::InternalError(szError);
        }
    }

    Function::ReturnValue ret = callMethod(attr.callable, in, opt, _iRetCount, out);
    if (ret == Function::Error)
    {
        return Function::Error;
    }

    return Function::OK;
}

Function::ReturnValue Object::callMethod(const std::wstring& method, typed_list& in, optional_list& opt, int _iRetCount, typed_list& out)
{
    Callable* call = def->getMethod(method);
    if (call == nullptr)
    {
        // function not found
        return Function::OK_NoResult;
    }

    return callMethod(call, in, opt, _iRetCount, out);
}
 
Function::ReturnValue Object::callMethod(Callable* call, typed_list& in, optional_list& opt, int _iRetCount, typed_list& out)
{
    if (call == nullptr)
    {
        // function not found
        return Function::OK_NoResult;
    }

    if (call->isMacro())
    {
        call->getAs<Macro>()->setParent(this);
    }

    try
    {
        scope.push(def->getMethodClassdef(call->getName()));
        Function::ReturnValue res = call->call(in, opt, _iRetCount, out);
        scope.pop();
        return res;
    }
    catch (ast::InternalError& e)
    {
        scope.pop();
        throw e;
    }
}

bool Object::hasMethod(const std::wstring& method)
{
    return def->getMethod(method) != nullptr;
}

bool Object::hasProperty(const std::wstring& property)
{
    return getProperty(property) != nullptr;
}

InternalType* Object::getProperty(const std::wstring& name)
{
    if (properties.find(name) != properties.end())
    {
        return properties[name];
    }

    return nullptr;
}

String* Object::getFields()
{
    std::vector<std::wstring> fields;

    for (auto&& p : def->getProperties())
    {
        if (hidden.find(p.first) == hidden.end())
        {
            fields.push_back(p.first);
        }
    }

    for (auto&& m : def->getMethods())
    {
        if (hidden.find(m.first) == hidden.end())
        {
            fields.push_back(m.first);
        }
    }

    String* pFields = new String(fields.size(), 1);
    for (int i = 0; i < fields.size(); ++i)
    {
        pFields->set(i, fields[i].data());
    }

    return pFields;
}
} // namespace types
