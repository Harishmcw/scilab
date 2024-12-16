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
    : name(name), properties(properties), methods(methods), enumerations(enumerations), superclass(superclass)
{
}

Classdef::~Classdef()
{
    sciprint("delete Classdef\n");
}

std::vector<Classdef*> Classdef::getSuperclass()
{
    if (superclass.size() > 0 && superclass.size() != supers.size())
    {
        supers.clear();
        for (auto&& s : superclass)
        {
            Classdef* def = symbol::Context::getInstance()->getClassdef(s);
            if (def)
            {
                supers.push_back(def);
            }
            else
            {
                sciprint("'%s' does not exist\n", scilab::UTF8::toUTF8(s).data());
            }
        }
    }

    return supers;
}

bool Classdef::invoke(typed_list& in, optional_list& opt, int _iRetCount, typed_list& out, const ast::Exp& e)
{
    Object* obj = new Object(this);
    obj->callConstructor(in, opt, _iRetCount, out);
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
        obj->callConstructor(e->second, opt, 1, out1);
        instances[e->first] = obj;

        out = obj;
        return true;
    }

    return false;
}

} // namespace types
