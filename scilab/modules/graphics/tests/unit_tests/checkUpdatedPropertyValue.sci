// =============================================================================
// Scilab ( https://www.scilab.org/ ) - This file is part of Scilab
// Copyright (C) 2023-2025 - Dassault Systèmes S.E - Vincent COUVERT
//
//  This file is distributed under the same license as the Scilab package.
// =============================================================================

function checkUpdatedPropertyValue(handle, property, expectedValue, absTol)
    arguments
        handle
        property
        expectedValue
        absTol = %nan
    end
    currentValue = get(handle, property);
    [flag, errmsg] = assert_checkequal(currentValue, expectedValue);
    iTime = 0;
    while (flag == %F & iTime < 20)
        sleep(100);
        iTime = iTime + 1;
        currentValue = get(handle, property);
        [flag, errmsg] = assert_checkequal(currentValue, expectedValue);
    end
    if isnan(absTol)
        assert_checkequal(currentValue, expectedValue);
    else
        assert_checkalmostequal(currentValue, expectedValue, [], absTol);
    end
endfunction
