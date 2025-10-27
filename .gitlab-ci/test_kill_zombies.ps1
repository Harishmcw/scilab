# Scilab ( http://www.scilab.org/ ) - This file is part of Scilab
# Copyright (C) 2025 - Dassault Systèmes S.E. - Clément DAVID
#
#
# This powershell script kill remaining child process at the end of test.
# It will ensure a clean Windows at job exit and output an error for the 
# module leaving zombies processes.
#

$errorAtExit = $false
$allProcesses = Get-Process

# filter processes by checking if current process is in their parent chain
$allProcesses |
Where-Object {
    $processToCheck = $_

    # traverse up the parent chain until we find our process or hit top
    while ($null -ne $processToCheck.Parent) {

        if ($processToCheck.Parent.Id -eq $currentProcessId) {
            Write-Verbose ("Found child process: $($processToCheck.Name) " + `
                    "ID: $($processToCheck.Id)")
            Stop-Process -Force $processToCheck
            $errorAtExit = $true
        }

        $processToCheck = $processToCheck.Parent
    }
}

if ($errorAtExit) {
    exit 1
}
