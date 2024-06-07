/*
 *  Scilab ( https://www.scilab.org/ ) - This file is part of Scilab
 *  Copyright (C) 2023 - Dassault Systemes - Bruno JOFRET
 *
 */

/**
** \file classdec.hxx
** Define the Class Declaration class.
*/

#ifndef AST_CLASSDEC_HXX
#define AST_CLASSDEC_HXX

#include <list>

#include "macro.hxx"

#include "context.hxx"
#include "dec.hxx"
#include "arraylistvar.hxx"
#include "seqexp.hxx"

namespace ast
{
/*
** \brief Abstract a Function Declaration node.
**
** \b Example: function foo(s : string) : int = (print(s); 2097)
*/
class ClassDec : public Dec
{
    // \name Ctor & dtor.
public:
    /*
    ** \brief Construct a Class Declaration node.
    ** \param location scanner position informations
    ** \param name of class
    ** \param list of enumeration
    ** \param list of properties
    ** \param list of methods
    */
    ClassDec (const Location& location,
                 symbol::Symbol name,
                 exps_t& superclasses,
                 exps_t& enumeration,
                 exps_t& properties,
                 exps_t& methods)
        : Dec (location),
          _name (name),
          _superclasses (superclasses),
          _enumeration (enumeration),
          _properties (properties),
          _methods (methods)
    {
    }

    virtual ~ClassDec ()
    {
    }

    virtual ClassDec* clone()
    {
        exps_t newSuperClasses;
        for (exps_t::const_iterator it = _superclasses.begin(); it != _superclasses.end(); ++it)
        {
            newSuperClasses.push_back(*it);
        }
        exps_t newEnumeration;
        for (exps_t::const_iterator it = _enumeration.begin(); it != _enumeration.end(); ++it)
        {
            newEnumeration.push_back(*it);
        }
        exps_t newMethods;
        for (exps_t::const_iterator it = _methods.begin(); it != _methods.end(); ++it)
        {
            newMethods.push_back(*it);
        }
        exps_t newProperties;
        for (exps_t::const_iterator it = _properties.begin(); it != _properties.end(); ++it)
        {
            newProperties.push_back(*it);
        }
        ClassDec* cloned = new ClassDec(getLocation(), getSymbol(), newSuperClasses, newEnumeration, newProperties, newMethods);
        return cloned;
    }

    // \name Visitors entry point.
public:
    // \brief Accept a const visitor
    virtual void accept (Visitor& v)
    {
        v.visit (*this);
    }
    // \brief Accept a non-const visitor
    virtual void accept (ConstVisitor& v) const
    {
        v.visit (*this);
    }


    // \name Accessors.
public:
    const symbol::Symbol & getSymbol(void) const
    {
        return _name;
    }

    const exps_t& getSuperClasses(void) const
    {
        return _superclasses;
    }

    exps_t& getSuperClasses(void)
    {
        return _superclasses;
    }

    const exps_t& getEnumeration(void) const
    {
        return _enumeration;
    }

    exps_t& getEnumeration(void)
    {
        return _enumeration;
    }

    const exps_t& getMethods(void) const
    {
        return _methods;
    }

    exps_t& getMethods(void)
    {
        return _methods;
    }

    const exps_t& getProperties(void) const
    {
        return _properties;
    }

    exps_t& getProperties(void)
    {
        return _properties;
    }

    virtual ExpType getType() const
    {
        return CLASSDEC;
    }

protected:
    symbol::Symbol _name;
    exps_t _superclasses;
    exps_t _enumeration;
    exps_t _methods;
    exps_t _properties;
};

} // namespace ast

#endif // !AST_CLASSDEC_HXX
