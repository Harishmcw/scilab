/*
 *  Scilab ( https://www.scilab.org/ ) - This file is part of Scilab
 *  Copyright (C) 2024 - 3DS - Antoine ELIAS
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
Object::Object(Classdef* classdef) : def(classdef)
{
    for (auto&& prop : classdef->getProperties())
    {
        properties[prop] = types::Double::Empty();
    }

    for (auto&& method : def->getMethods())
    {
        Macro* m = method.second->getAs<Macro>();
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

        Macro* clone = new Macro(m->getName(), *inputs, *outputs, *body, classdef->getName());
        clone->setParent(this);
        clone->IncreaseRef();
        methods[method.first] = clone;
    }

    // add undefined useful overload
    if (methods.find(L"disp") == methods.end())
    {
        methods[L"disp"] = Function::createFunction(L"disp", this, &Object::object_disp, def->getName());
    }

    if (methods.find(L"outline") == methods.end())
    {
        methods[L"outline"] = Function::createFunction(L"outline", this, &Object::object_outline, def->getName());
    }

    if (methods.find(L"eq") == methods.end())
    {
        methods[L"eq"] = Function::createFunction(L"eq", this, &Object::object_eq, def->getName());
    }

    if (methods.find(L"ne") == methods.end())
    {
        methods[L"ne"] = Function::createFunction(L"ne", this, &Object::object_ne, def->getName());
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

UserType* Object::insert(typed_list* _pArgs, InternalType* _pSource)
{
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
    Function::ReturnValue ret = callMethod(def->getName(), in, opt, _iRetCount, out);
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
        //function not found
        return Function::OK_NoResult;
    }

    call->getAs<Macro>()->setParent(this);
    return call->call(in, opt, _iRetCount, out);
}

Object::~Object()
{
    //sciprint("delete obj\n");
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

/* gateways for default overload*/
types::Function::ReturnValue Object::object_disp(types::typed_list& in, int _iRetCount, types::typed_list& out)
{
    sciprint("Object::object_disp\n");
    return types::Function::OK;
}

types::Function::ReturnValue Object::object_outline(types::typed_list& in, int _iRetCount, types::typed_list& out)
{
    sciprint("Object::object_outline\n");
    std::wostringstream ostr;
    ostr << " " << def->getName() << " object";
    out.push_back(new types::String(ostr.str().data()));
    return types::Function::OK;
}

types::Function::ReturnValue Object::object_eq(types::typed_list& in, int _iRetCount, types::typed_list& out)
{
    sciprint("Object::object_eq\n");
    out.push_back(types::Bool::True());
    return types::Function::OK;
}

types::Function::ReturnValue Object::object_ne(types::typed_list& in, int _iRetCount, types::typed_list& out)
{
    sciprint("Object::object_ne\n");
    out.push_back(types::Bool::False());
    return types::Function::OK;
}
} // namespace types
