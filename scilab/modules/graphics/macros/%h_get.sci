// Scilab ( http://www.scilab.org/ ) - This file is part of Scilab
// Copyright (C) INRIA
// Copyright (C) 2012 - 2016 - Scilab Enterprises
// Copyright (C) 2019 - Stéphane MOTTELET
//
// This file is hereby licensed under the terms of the GNU GPL v2.0,
// pursuant to article 5.3.4 of the CeCILL v.2.1.
// This file was originally licensed under the terms of the CeCILL v2.1,
// and continues to be available under such terms.
// For more information, see the COPYING file which you should have received
// along with this program.


function out_vect = %h_get(varargin)
    out_vect = [];
    if (size(varargin) == 2)
        hdl = varargin(1)
        prop = varargin(2)
        nh = size(hdl, "*");
        if nh == 1
            // scalar handle and unknown property -> looking
            // for overloaded handle/property user overload
            hdlType = get(hdl, "type");
            getCmd = msprintf("%%%get_%s_%s_property(hdl, prop)", convstr(hdlType), convstr(prop))
            [out_vect, iErr] = evstr(getCmd)
            if iErr
                msg = _("%s: Unknown property: %s for ''%s'' handles.\n");
                error(msprintf(msg, "get", prop, hdlType))
            end
        else
            for i=1:nh
                out_vect = [out_vect ; get(hdl(i), prop)]
            end
        end
    elseif (size(varargin) == 1)
        prop = varargin(1)
        out_vect = get(prop)
    end
endfunction
