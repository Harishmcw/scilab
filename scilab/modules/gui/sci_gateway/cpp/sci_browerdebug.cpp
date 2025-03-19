/*
 * Scilab ( https://www.scilab.org/ ) - This file is part of Scilab
 * Copyright (C) 2025 - 3DS - Antoine ELIAS
 *
 * For more information, see the COPYING file which you should have received
 * along with this program.
 *
 */

#include "gui_gw.hxx"
#include "function.hxx"
#include "graphichandle.hxx"
#include "CallScilabBridge.hxx"

extern "C"
{
#include "HandleManagement.h"
#include "getScilabJavaVM.h"
#include "Scierror.h"
}

static const std::string funname = "browserdebug";

types::Function::ReturnValue sci_browserdebug(types::typed_list& in, int _iRetCount, types::typed_list& /*out*/)
{
    if (in.size() != 1)
    {
        Scierror(77, _("%s: Wrong number of input argument(s): %d expected.\n"), funname.data(), 1);
        return types::Function::Error;
    }

    if (in[0]->isHandle() == false)
    {
        Scierror(999, _("%s: Wrong type for input argument #%d: A handle expected.\n"), funname.data(), 1);
        return types::Function::Error;
    }

    types::GraphicHandle* h = in[0]->getAs<types::GraphicHandle>();
    int uid = getObjectFromHandle((long)h->get()[0]);
    org_scilab_modules_gui_bridge::CallScilabBridge::browserDebug(getScilabJavaVM(), uid);
    return types::Function::OK;
}
