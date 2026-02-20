// =============================================================================
// Scilab ( https://www.scilab.org/ ) - This file is part of Scilab
// Copyright (C) 2023-2025 - Dassault Systèmes S.E - Vincent COUVERT
//
//  This file is distributed under the same license as the Scilab package.
// =============================================================================

function checkUpdatedPropertyValue(handle, property, expectedValue, absTol, verbose)
    arguments
        handle
        property
        expectedValue
        absTol = %nan
        verbose = %F
    end

    flag = %F;
    iTime = 0;

    while (flag == %F & iTime < 20)
        currentValue = get(handle, property);
        if isnan(absTol)
            [flag, errmsg] = assert_checkequal(currentValue, expectedValue);
        else
            [flag, errmsg] = assert_checkalmostequal(currentValue, expectedValue, [], absTol);
        end
        if verbose then
            disp(currentValue)
        end
        sleep(100);
        iTime = iTime + 1;
    end
    if isnan(absTol)
        assert_checkequal(currentValue, expectedValue);
    else
        assert_checkalmostequal(currentValue, expectedValue, [], absTol);
    end
endfunction
