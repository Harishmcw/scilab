/*
 *  Scilab ( https://www.scilab.org/ ) - This file is part of Scilab
 *  Copyright (C) 2024 - 3DS - Antoine ELIAS
 *
 * For more information, see the COPYING file which you should have received
 * along with this program.
 */

#include "object.hxx"
#include "macro.hxx"
#include "runvisitor.hxx"

extern "C"
{
#include "sciprint.h"
}

namespace types
{
Object::Object(Classdef* classdef) : def(classdef)
{
    //classdef
    loadClassdef(classdef);

    // add undefined useful overload
    AddHelper(L"disp", &Object::object_disp);
    AddHelper(L"outline", &Object::object_outline);
    AddHelper(L"eq", &Object::object_eq);
    AddHelper(L"ne", &Object::object_ne);
}

//copy cstor called by clone
Object::Object(const Object& obj)
{
    def = obj.def;
    loadClassdef(def);

    for (auto&& prop : obj.properties)
    {
        InternalType* old = properties[prop.first];
        old->DecreaseRef();
        old->killMe();

        InternalType* val = prop.second->clone();
        properties[prop.first] = val;
        val->IncreaseRef();
    }

    // add undefined useful overload
    AddHelper(L"disp", &Object::object_disp);
    AddHelper(L"outline", &Object::object_outline);
    AddHelper(L"eq", &Object::object_eq);
    AddHelper(L"ne", &Object::object_ne);
}

void Object::AddHelper(const std::wstring& name, Function::ReturnValue(Object::* _pFunc)(typed_list&, int, typed_list&))
{
    if (methods.find(name) == methods.end())
    {
        methods[name] = Function::createFunction(name, this, _pFunc, def->getName());
        hidden.insert(name);
    }
}

Object::~Object()
{
    sciprint("delete obj\n");
    for (auto&& prop : properties)
    {
        prop.second->DecreaseRef();
        prop.second->killMe();
    }

    for (auto&& method : methods)
    {
        method.second->DecreaseRef();
        method.second->killMe();
    }
}

void Object::loadClassdef(Classdef* def)
{
    // superclass
    for (auto&& s : def->getSuperclass())
    {
        loadClassdef(s);
    }

    for (auto&& prop : def->getProperties())
    {
        if (prop.second.arg.default_value == nullptr)
        {
            InternalType* pIT = types::Double::Empty();
            pIT->IncreaseRef();
            //remove previous instance from superclass
            if (properties.find(prop.first) != properties.end())
            {
                properties[prop.first]->DecreaseRef();
                properties[prop.first]->killMe();
            }

            properties[prop.first] = pIT;
        }
        else
        {
            ast::RunVisitor* exec = (ast::RunVisitor*)ConfigVariable::getDefaultVisitor();
            prop.second.arg.default_value->accept(*exec);
            InternalType* pIT = exec->getResult();
            if (pIT == nullptr || pIT->isAssignable() == false)
            {
                char msg[128];
                os_sprintf(msg, _("%s: Unable to evaluate default value.\n"), scilab::UTF8::toUTF8(prop.first).data());
                throw ast::InternalError(scilab::UTF8::toWide(msg), 999, prop.second.arg.default_value->getLocation());
            }

            pIT->IncreaseRef();

            // remove previous instance from superclass
            if (properties.find(prop.first) != properties.end())
            {
                properties[prop.first]->DecreaseRef();
                properties[prop.first]->killMe();
            }

            properties[prop.first] = pIT;
            delete exec;
        }
    }

    for (auto&& method : def->getMethods())
    {
        Macro* m = method.second.callable->getAs<Macro>();
        std::vector<symbol::Variable*>* inputs = new std::vector<symbol::Variable*>();
        for (auto&& i : *m->getInputs())
        {
            inputs->push_back(i);
        }

        std::vector<symbol::Variable*>* outputs = new std::vector<symbol::Variable*>();
        for (auto&& o : *m->getOutputs())
        {
            outputs->push_back(o);
        }

        ast::SeqExp* body = m->getBody()->clone()->getAs<ast::SeqExp>();

        Macro* macro = new Macro(m->getName(), *inputs, *outputs, *body, def->getName());
        macro->setParent(this);
        macro->IncreaseRef();

        // remove previous instance from superclass
        if (methods.find(method.first) != methods.end())
        {
            methods[method.first]->DecreaseRef();
            methods[method.first]->killMe();
        }

        if (method.first == def->getName())
        {
            hidden.insert(method.first);
        }
        else
        {
            methods[method.first] = macro;
        }
    }
}

bool Object::invoke(typed_list& in, optional_list& /*opt*/, int /*_iRetCount*/, typed_list& out, const ast::Exp& /*e*/)
{
    return true;
}

bool Object::extract(const std::wstring& name, InternalType*& out)
{
    auto p = properties.find(name);
    if (p != properties.end())
    {
        out = p->second;
        return true;
    }

    out = getMethod(name);
    return out != nullptr;
}

Object* Object::insert(typed_list* _pArgs, InternalType* _pSource)
{
    Object* pIT = checkRef(this, &Object::insert, _pArgs, _pSource);
    if (pIT != this)
    {
        return pIT;
    }

    std::wstring field((*_pArgs)[0]->getAs<types::String>()->get(0));
    if (properties.find(field) != properties.end())
    {
        InternalType* old = properties[field];
        old->DecreaseRef();
        old->killMe();

        properties[field] = _pSource;
        _pSource->IncreaseRef();
        return this;
    }

    std::wostringstream os;
    os << _W("Wrong insertion: property does not exist.\n");
    throw ast::InternalError(os.str());
}

Function::ReturnValue Object::callConstructor(typed_list& in, optional_list& opt, int _iRetCount, typed_list& out)
{
    for (auto&& s : def->getSuperclass())
    {
        if (callSuperclassContructor(s, in, opt, _iRetCount, out) == Function::Error)
        {
            return Function::Error;
        }
    }

    Function::ReturnValue ret = callMethod(def->getName(), in, opt, _iRetCount, out);
    if (ret == Function::Error)
    {
        return Function::Error;
    }

    return Function::OK;
}

Function::ReturnValue Object::callSuperclassContructor(Classdef* super, typed_list & in, optional_list& opt, int _iRetCount, typed_list& out)
{
    for (auto&& s : super->getSuperclass())
    {
        callSuperclassContructor(s, in, opt, _iRetCount, out);
    }

    Function::ReturnValue ret = callMethod(super->getName(), in, opt, _iRetCount, out);
    if (ret == Function::Error)
    {
        return Function::Error;
    }

    return Function::OK;
}

Function::ReturnValue Object::callMethod(const std::wstring& method, typed_list& in, optional_list& opt, int _iRetCount, typed_list& out)
{
    Callable* call = getMethod(method);
    if (call == nullptr)
    {
        // function not found
        return Function::OK_NoResult;
    }

    call->getAs<Macro>()->setParent(this);
    return call->call(in, opt, _iRetCount, out);
}

bool Object::hasMethod(const std::wstring& method)
{
    return methods.find(method) != methods.end();
}

Callable* Object::getMethod(const std::wstring& method)
{
    if (hasMethod(method))
    {
        return methods[method];
    }

    return nullptr;
}

bool Object::hasProperty(const std::wstring& property)
{
    return properties.find(property) != properties.end();
}

InternalType* Object::getProperty(const std::wstring& property)
{
    if (hasProperty(property))
    {
        return properties[property];
    }

    return nullptr;
}

types::String* Object::getFields()
{
    std::vector<std::wstring> fields;

    for (auto&& p : properties)
    {
        if (hidden.find(p.first) == hidden.end())
        {
            fields.push_back(p.first);
        }
    }

    for (auto&& m : methods)
    {
        if (hidden.find(m.first) == hidden.end())
        {
            fields.push_back(m.first);
        }
    }

    types::String* pFields = new types::String(fields.size(), 1);
    for (int i = 0; i < fields.size(); ++i)
    {
        pFields->set(i, fields[i].data());
    }

    return pFields;
}

/* gateways for default overload*/
types::Function::ReturnValue Object::object_disp(types::typed_list& in, int _iRetCount, types::typed_list& out)
{
    //sciprint("Object::object_disp\n");
    return types::Function::OK;
}

types::Function::ReturnValue Object::object_outline(types::typed_list& in, int _iRetCount, types::typed_list& out)
{
    //sciprint("Object::object_outline\n");
    std::wostringstream ostr;
    ostr << " " << def->getName() << " object";
    out.push_back(new types::String(ostr.str().data()));
    return types::Function::OK;
}

types::Function::ReturnValue Object::object_eq(types::typed_list& in, int _iRetCount, types::typed_list& out)
{
    sciprint("Object::object_eq\n");
    out.push_back(new types::Bool(in[0] == in[1]));
    return types::Function::OK;
}

types::Function::ReturnValue Object::object_ne(types::typed_list& in, int _iRetCount, types::typed_list& out)
{
    sciprint("Object::object_ne\n");
    out.push_back(new types::Bool(in[0] != in[1]));
    return types::Function::OK;
}
} // namespace types
