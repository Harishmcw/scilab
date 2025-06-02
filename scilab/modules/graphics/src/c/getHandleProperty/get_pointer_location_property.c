/*
 * Scilab ( http://www.scilab.org/ ) - This file is part of Scilab
 * Copyright (C) 2021 - Stéphane Mottelet
 *
 * This file is hereby licensed under the terms of the GNU GPL v3.0,
 * For more information, see the COPYING file which you should have received
 * along with this program.
 *
 */

/*-------------------------------------------------------------------------*/
/* file: get_pointer_location_property.c                                   */
/* desc : function to retrieve in Scilab  mouse pointer screen coordinates */
/*-------------------------------------------------------------------------*/

#include <stdlib.h>

#include "getHandleProperty.h"
#include "GetProperty.h"
#include "returnProperty.h"
#include "Scierror.h"
#include "localization.h"

#include "getGraphicObjectProperty.h"
#include "graphicObjectProperties.h"

/*------------------------------------------------------------------------*/
void* get_pointer_location_property(void* _pvCtx, int iObjUID)
{
    double pointerLocation[2];
    int* location = NULL;
    getGraphicObjectProperty(iObjUID, __GO_POINTER_LOCATION__, jni_int_vector, (void **)&location);

    if (location == NULL)
    {
        Scierror(999, _("'%s' property does not exist for this handle.\n"), "pointer_location");
        return NULL;
    }

    pointerLocation[0] = (double) location[0];
    pointerLocation[1] = (double) location[1];

    return sciReturnRowVector(pointerLocation, 2);

}
/*------------------------------------------------------------------------*/
