#!/usr/bin/env bash
#
# Scilab ( http://www.scilab.org/ ) - This file is part of Scilab
# Copyright (C) 2026 - Dassault Systèmes S.E. - Vincent COUVERT
#
#
# Builder script for building macOS version.
#

cd scilab || exit 1
git clone --branch minor https://gitlab.com/mottelet/mac-os-scilab-packaging.git
sh mac-os-scilab-packaging/scripts/build.sh
