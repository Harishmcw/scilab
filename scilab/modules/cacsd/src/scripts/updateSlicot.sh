#!/bin/bash

# Scilab ( https://www.scilab.org/ ) - This file is part of Scilab
# Copyright (C) 2025 - Dassault Systèmes S.E. - Vincent COUVERT

# This script update SLICOT files embedded in Scilab

git restore ../slicot

NEWSLICOTDIR=SLICOT-Reference-5.9/src

SCILABSLICOTDIR=../slicot
SCILABFILES=`ls ${SCILABSLICOTDIR}/*.f`

# Convert to UPPERCASE
for ff in ${SCILABFILES}
do
    SLICOTFILE=`basename ${ff%.f}` # Get filename
    SLICOTFILE=${SLICOTFILE^^}.f # Convert to uppercase
    if [ "$ff" = "${SCILABSLICOTDIR}/select.f" ]; then
        cp ${NEWSLICOTDIR}/${SLICOTFILE,,} ${ff}
    elif [ "$ff" = "${SCILABSLICOTDIR}/Ex-schur.f" ]; then
        #cp ${NEWSLICOTDIR}/${SLICOTFILE,,} ${ff}
        rm ${ff}
        cp ${NEWSLICOTDIR}/SB02MV.f ${SCILABSLICOTDIR}/sb02mv.f
        cp ${NEWSLICOTDIR}/SB02MW.f ${SCILABSLICOTDIR}/sb02mw.f
        cp ${NEWSLICOTDIR}/SB02OX.f ${SCILABSLICOTDIR}/sb02ox.f
        cp ${NEWSLICOTDIR}/SB02OW.f ${SCILABSLICOTDIR}/sb02ow.f
        cp ${NEWSLICOTDIR}/SB02MV.f ${SCILABSLICOTDIR}/ZB02MV.f
        cp ${NEWSLICOTDIR}/SB02MW.f ${SCILABSLICOTDIR}/ZB02MW.f
        cp ${NEWSLICOTDIR}/SB02OX.f ${SCILABSLICOTDIR}/ZB02OX.f
        cp ${NEWSLICOTDIR}/SB02OW.f ${SCILABSLICOTDIR}/ZB02OW.f
    elif [ "$ff" = "${SCILABSLICOTDIR}/ZB02MV.f" ]; then
        cp ${NEWSLICOTDIR}/SB02MV.f ${SCILABSLICOTDIR}/ZB02MV.f
    elif [ "$ff" = "${SCILABSLICOTDIR}/ZB02MW.f" ]; then
        cp ${NEWSLICOTDIR}/SB02MW.f ${SCILABSLICOTDIR}/ZB02MW.f
    elif [ "$ff" = "${SCILABSLICOTDIR}/ZB02OX.f" ]; then
        cp ${NEWSLICOTDIR}/SB02OX.f ${SCILABSLICOTDIR}/ZB02OX.f
    elif [ "$ff" = "${SCILABSLICOTDIR}/ZB02OW.f" ]; then
        cp ${NEWSLICOTDIR}/SB02OW.f ${SCILABSLICOTDIR}/ZB02OW.f
    elif [ "$ff" = "${SCILABSLICOTDIR}/ZB03OD.f" ]; then
        cp ${NEWSLICOTDIR}/MB03OD.f ${SCILABSLICOTDIR}/ZB03OD.f
    else
        cp ${NEWSLICOTDIR}/${SLICOTFILE} ${ff}
    fi
done

# New dependencies
cp ${NEWSLICOTDIR}/MA02HD.f ${SCILABSLICOTDIR}/ma02hd.f
cp ${NEWSLICOTDIR}/MB01RB.f ${SCILABSLICOTDIR}/mb01rb.f
cp ${NEWSLICOTDIR}/MB01UY.f ${SCILABSLICOTDIR}/mb01uy.f

SCILABFILES=`ls ${SCILABSLICOTDIR}/*.f`

# Convert to UPPERCASE
for ff in ${SCILABFILES}
do
    # Apply patches
    if test -f patches/`basename ${ff}`.patch; then
        #echo "Patch ${ff}"
        patch -N -p0 ${ff} < patches/`basename ${ff}`.patch
    fi
done

# diff -Naru SLICOT-Reference-5.9/src/AB01ND.f ../slicot/ab01nd.f > patches/ab01nd.f.patch
# diff -Naru SLICOT-Reference-5.9/src/AB01OD.f ../slicot/ab01od.f > patches/ab01od.f.patch
# diff -Naru SLICOT-Reference-5.9/src/SB02QD.f ../slicot/sb02qd.f > patches/sb02qd.f.patch
# diff -Naru SLICOT-Reference-5.9/src/SB02SD.f ../slicot/sb02sd.f > patches/sb02sd.f.patch
# diff -Naru SLICOT-Reference-5.9/src/SB03MD.f ../slicot/sb03md.f > patches/sb03md.f.patch
# diff -Naru SLICOT-Reference-5.9/src/SB03OD.f ../slicot/sb03od.f > patches/sb03od.f.patch
# diff -Naru SLICOT-Reference-5.9/src/SB04PD.f ../slicot/sb04pd.f > patches/sb04pd.f.patch
# diff -Naru SLICOT-Reference-5.9/src/TB01WD.f ../slicot/tb01wd.f > patches/tb01wd.f.patch

# diff -Naru SLICOT-Reference-5.9/src/select.f ../slicot/select.f > patches/select.f.patch

# diff -Naru SLICOT-Reference-5.9/src/SB02MV.f ../slicot/ZB02MV.f > patches/ZB02MV.f.patch
# diff -Naru SLICOT-Reference-5.9/src/SB02MW.f ../slicot/ZB02MW.f > patches/ZB02MW.f.patch
# diff -Naru SLICOT-Reference-5.9/src/SB02OX.f ../slicot/ZB02OX.f > patches/ZB02OX.f.patch
# diff -Naru SLICOT-Reference-5.9/src/SB02OW.f ../slicot/ZB02OW.f > patches/ZB02OW.f.patch

# diff -Naru SLICOT-Reference-5.9/src/AB13MD.f ../slicot/ab13md.f > patches/ab13md.f.patch
# diff -Naru SLICOT-Reference-5.9/src/SB04MD.f ../slicot/sb04md.f > patches/sb04md.f.patch
# diff -Naru SLICOT-Reference-5.9/src/SB04QD.f ../slicot/sb04qd.f > patches/sb04qd.f.patch

# diff -Naru SLICOT-Reference-5.9/src/MB03OD.f ../slicot/ZB03OD.f > patches/ZB03OD.f.patch
