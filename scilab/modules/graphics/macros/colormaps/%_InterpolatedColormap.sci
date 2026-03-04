// Scilab ( https://www.scilab.org/ ) - This file is part of Scilab
// Copyright (C) 2023 - Dassault Systèmes S.E. - Bruno JOFRET
// Copyright (C) 2026 - UTC - Stéphane MOTTELET
//
// This file is hereby licensed under the terms of the GNU GPL v2.0,
// pursuant to article 5.3.4 of the CeCILL v.2.1.
// This file was originally licensed under the terms of the CeCILL v2.1,
// and continues to be available under such terms.
// For more information, see the COPYING file which you should have received
// along with this program.

function cmap = %_InterpolatedColormap(data, cmapSize, interpMode)

    // Internal/Private function used to generate colormaps based on https://colorbrewer2.org/ data

    if cmapSize == 0 then
        cmap = [];
        return
    end

    if size(data,2) == 4
        pIndexes = data(:,1);
    else
        pIndexes = linspace(0,1,size(data,1));
    end    
    
    if cmapSize == 1
        indexes = 0;
    else
        indexes = linspace(0,1,cmapSize);
    end

    cmap = interp1(pIndexes, data(:,$-2:$), indexes, interpMode);

    // may be necessary when using interpMode == "spline" 
    cmap = max(0,min(1,cmap));
endfunction
