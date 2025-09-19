/*
 *  Scilab ( https://www.scilab.org/ ) - This file is part of Scilab
 *  Copyright (C) 2025 - Dassault Système S.E. - Antoine ELIAS
 * 
 * For more information, see the COPYING file which you should have received
 * along with this program.
 */

#ifndef __OBJECTMETHOD_HXX__
#define __OBJECTMETHOD_HXX__

#include "callable.hxx"
#include "object.hxx"

namespace types
{
class EXTERN_AST ObjectMethod : public Callable
{
public:
    ObjectMethod(Object* obj, Callable* cal);
    virtual ~ObjectMethod();
    virtual std::wstring getTypeStr() const override
    {
        return callable->getTypeStr();
    }
    virtual std::wstring getShortTypeStr() const override
    {
        return callable->getShortTypeStr();
    }

    bool isA(const std::wstring& type)
    {
        return type == getTypeStr();
    }
    
    bool isObjectMethod(void) override
    {
        return true;
    }

    ObjectMethod* clone() override { return new ObjectMethod(object, callable); }

    inline ScilabType getType(void) override
    {
        return callable->getType();
    }
    inline ScilabId getId(void) override
    {
        return callable->getId();
    }

    bool toString(std::wostringstream& ostr) override
    {
        ostr << L"ObjectMethod: " << object->getClassdef()->getName() << "." << callable->getName();
        return true;
    }

    virtual ReturnValue call(typed_list& in, optional_list& opt, int _iRetCount, typed_list& out);

private:
    Object* object;
    Callable* callable;
};

} // namespace types

#endif /* !__OBJECTMETHOD_HXX__ */
