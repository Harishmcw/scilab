/*
 *  Scilab ( https://www.scilab.org/ ) - This file is part of Scilab
 *  Copyright (C) 2024 - 3DS - Antoine ELIAS
 *
 * For more information, see the COPYING file which you should have received
 * along with this program.
 */

#include "classdef.hxx"
#include "object.hxx"
#include "context.hxx"

extern "C"
{
#include "sciprint.h"
}

namespace types
{
Classdef::Classdef(const std::wstring& name,
        std::map<std::wstring, OBJ_ATTR>& properties,
        std::map<std::wstring, OBJ_ATTR>& methods,
        std::map<std::wstring, std::vector<types::InternalType*>>& enumerations, 
        std::vector<std::wstring>& superclass)
    : name(name), properties(properties), methods(methods), enumerations(enumerations)
{
    for (auto&& s : superclass)
    {
        Classdef* def = symbol::Context::getInstance()->getClassdef(s);
        if (def)
        {
            supers.push_back({s, def});
        }
        else
        {
            char msg[128];
            os_sprintf(msg, _("'%s' does not exist\n"), scilab::UTF8::toUTF8(s).data());
            throw ast::InternalError(scilab::UTF8::toWide(msg));
        }
    }
}

Classdef::~Classdef()
{
    sciprint("delete Classdef\n");
    for (auto&& i : instances)
    {
        i.second->DecreaseRef();
        i.second->killMe();
    }

    for (auto&& e : enumerations)
    {
        for (auto&& it : e.second)
        {
            it->DecreaseRef();
            it->killMe();
        }
    }
}

std::vector<std::tuple<std::wstring, Classdef*>> Classdef::getSuperclass()
{
    return supers;
}

bool Classdef::invoke(typed_list& in, optional_list& opt, int _iRetCount, typed_list& out, const ast::Exp& e)
{
    Object* obj = new Object(this);
    obj->IncreaseRef();
    obj->callConstructor(in, opt, _iRetCount, out);
    obj->DecreaseRef();
    out.push_back(obj);
    return true;
}

bool Classdef::extract(const std::wstring& name, InternalType*& out)
{
    auto p = instances.find(name);
    if (p != instances.end())
    {
        out = p->second;
        return true;
    }

    auto e = enumerations.find(name);
    if (e != enumerations.end())
    {
        optional_list opt;
        typed_list out1;

        Object* obj = new Object(this);
        obj->IncreaseRef();
        obj->callConstructor(e->second, opt, 0, out1);
        instances[e->first] = obj;

        out = obj;
        return true;
    }
    
    return false;
}

std::wstring Classdef::getPropertyClassdef(const std::wstring& name)
{
    auto p = properties.find(name);
    if (p != properties.end())
    {
        return this->name;
    }

    for (auto&& s : supers)
    {
        std::wstring p = std::get<1>(s)->getPropertyClassdef(name);
        if (p != L"")
        {
            return p;
        }
    }
    return L"";
}

std::wstring Classdef::getMethodClassdef(const std::wstring& name)
{
    auto p = methods.find(name);
    if (p != methods.end())
    {
        return this->name;
    }

    for (auto&& s : supers)
    {
        std::wstring p = std::get<1>(s)->getMethodClassdef(name);
        if (p != L"")
        {
            return p;
        }
    }
    return L"";
}

std::vector<std::wstring> Classdef::getPublicProperties()
{
    std::vector<std::wstring> props;
    for (auto&& p : properties)
    {
        if (p.second.access == AccessModifier::PUBLIC)
        {
            props.push_back(p.first);
        }
    }

    for (auto&& s : supers)
    {
        auto p = std::get<1>(s)->getPublicProperties();
        props.insert(props.end(), p.begin(), p.end());
    }

    return props;
}

std::vector<std::wstring> Classdef::getPublicMethods()
{
    std::vector<std::wstring> m;
    for (auto&& p : methods)
    {
        if (p.second.access == AccessModifier::PUBLIC)
        {
            m.push_back(p.first);
        }
    }

    for (auto&& s : supers)
    {
        auto p = std::get<1>(s)->getPublicMethods();
        m.insert(m.end(), p.begin(), p.end());
    }

    return m;
}
} // namespace types