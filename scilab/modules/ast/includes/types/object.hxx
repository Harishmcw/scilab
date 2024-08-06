/*
 *  Scilab ( https://www.scilab.org/ ) - This file is part of Scilab
 *  Copyright (C) 2024 - Dassault Systemes - Bruno JOFRET
 *
 *
 */

#ifndef __OBJECT_HXX__
#define __OBJECT_HXX__

#include "user.hxx"

namespace types
{
class Object : public UserType
{
public:
    Object()
    {
        m_wstName = L"Object";
        m_parentClassName = L"Class";
    }

    Object(std::wstring _wstName, std::wstring _parentClassName)
    {
        m_wstName = _wstName;
        m_parentClassName = _parentClassName;
    }

    virtual ~Object() {}

    bool hasToString()
    {
        return true;
    }

    std::wstring getTypeStr() const
    {
        return m_parentClassName;
    }

    std::wstring getShortTypeStr() const
    {
        return m_parentClassName;
    }

    bool isClass(void)
    {
        return true;
    }

    bool toString(std::wostringstream& ostr)
    {
        ostr << m_wstName << std::endl;
        return true;
    }

    Object* clone()
    {
        this->IncreaseRef();
        return this;
    }

    bool isAssignable(void)
    {
        return true;
    }

    bool operator==(const InternalType& it)
    {
        return (&it == this);
    }

    virtual Bool* equal(UserType*& ut)
    {
        return new types::Bool(ut == this ? 1 : 0);
    }


protected:
    std::wstring m_wstName;  
    std::wstring m_parentClassName;
};
}

#endif /* !__CLASS_HXX__ */
