/*
 *  Scilab ( https://www.scilab.org/ ) - This file is part of Scilab
 *  Copyright (C) 2025 - Dassault Systèmes S.E. - Antoine ELIAS
 *
 * For more information, see the COPYING file which you should have received
 * along with this program.
 */

#include "core_gw.hxx"
#include "function.hxx"
#include "string.hxx"

#include "inlinehelp.hxx"

extern "C"
{
#include "Scierror.h"
#include "charEncoding.h"
#include "localization.h"
#include "sci_malloc.h"
#include "sciprint.h"
}

types::Function::ReturnValue sci_help(types::typed_list& in, int _iRetCount, types::typed_list& out)
{
    if (in.size() != 1 || !in[0]->isString() || !in[0]->getAs<types::String>()->isScalar())
    {
        Scierror(999, _("%s: Wrong type for input argument #%d: scalar string expected.\n"), "help", 1);
        return types::Function::Error;
    }

    if (_iRetCount > 1)
    {
        Scierror(999, _("%s: Wrong number of output argument(s): %d expected.\n"), "help", 1);
        return types::Function::Error;
    }

    std::wstring content;
    inlineHelp(in[0]->getAs<types::String>()->get(0), content);

    if (content.size() != 0)
    {
        char* c = wide_string_to_UTF8(content.data());
        std::string str(c);
        int offset = 0;
        while (offset < str.size())
        {
            sciprint("%s", str.substr(offset, 2048).data());
            offset += 2048;
        }

        sciprint("\n");
    }
    return types::Function::OK;
}
