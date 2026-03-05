#!/usr/bin/env bash
#
# Scilab ( http://www.scilab.org/ ) - This file is part of Scilab
# Copyright (C) 2026 - Dassault Systèmes S.E. - Vincent COUVERT
#
#
# Builder script for building macOS version.
#

rm -rf mac-os-scilab-packaging # Remove tools if already present to be sure to use latest version
git clone --branch minor https://gitlab.com/mottelet/mac-os-scilab-packaging.git # Clone latest version
open --wait-apps --new --fresh -a Terminal.app  mac-os-scilab-packaging/scripts/build.sh
