/*
 *  Scilab ( https://www.scilab.org/ ) - This file is part of Scilab
 *  Copyright (C) 2024 - Dassault Systemes - Bruno JOFRET
 *
 *
 */

#ifndef __CLASS_HXX__
#define __CLASS_HXX__

#include <map>

#include "symbol.hxx"
#include "double.hxx"
#include "object.hxx"
#include "user.hxx"

namespace types
{
class Class : public UserType
{
public:
    Class()
    {
        m_wstName = L"Class";
    }

    Class(std::wstring _wstName)
    {
        m_wstName = _wstName;
    }

    virtual ~Class() {}

    bool hasToString()
    {
        return true;
    }

    std::wstring getTypeStr() const
    {
        return L"class";
    }

    std::wstring getShortTypeStr() const
    {
        return L"cl";
    }

    std::wstring getName() const
    {
        return m_wstName;
    }

    bool isClass(void)
    {
        return true;
    }

    bool toString(std::wostringstream& ostr)
    {
        ostr << m_wstName << L" with properties :" << std::endl;
        ostr << m_wstName << L" with enumeration :" << std::endl;
        for(auto it = m_staticObjects.begin(); it != m_staticObjects.end(); ++it)
        {
            ostr << "    " << it->first << std::endl;
        }
        return true;
    }

    Class* clone()
    {
        this->IncreaseRef();
        return this;
    }

    bool extract(const std::wstring& name, InternalType *&out)
    {
        auto pos = m_staticObjects.find(symbol::Symbol(name));
        if (pos == m_staticObjects.end())
        {
            return false;
        }
        else
        {
            out = pos->second;
            return true;
        }
    }

    virtual bool isAssignable(void)
    {
        return false;
    }

    void addStaticObject(symbol::Symbol sName, types::Object *pObject)
    {
        m_staticObjects[sName] = pObject;
    }

protected:
    std::wstring m_wstName;
    std::map<symbol::Symbol, types::Object*> m_staticObjects;
};
}

#endif /* !__CLASS_HXX__ */
