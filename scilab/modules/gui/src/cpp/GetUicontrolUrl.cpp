/*
 * Scilab ( https://www.scilab.org/ ) - This file is part of Scilab
 * Copyright (C) 2008 - INRIA - Vincent COUVERT
 * Copyright (C) 2011 - DIGITEO - Vincent COUVERT
 * Get the callback string of an uicontrol or uimenu
 *
 * Copyright (C) 2012 - 2016 - Scilab Enterprises
 *
 * This file is hereby licensed under the terms of the GNU GPL v2.0,
 * pursuant to article 5.3.4 of the CeCILL v.2.1.
 * This file was originally licensed under the terms of the CeCILL v2.1,
 * and continues to be available under such terms.
 * For more information, see the COPYING file which you should have received
 * along with this program.
 *
 */

extern "C"
{
#include "GetUicontrol.h"
}

void* GetUicontrolUrl(void* _pvCtx, int iObjUID)
{
    char* url = NULL;
    void* status = NULL;

    getGraphicObjectProperty(iObjUID, __GO_UI_URL__, jni_string, (void**)&url);

    if (url == NULL)
    {
        Scierror(999, _("'%s' property does not exist for this handle.\n"), "Url");
        return NULL;
    }

    status = sciReturnString(url);
    delete[] url;
    return status;
}
