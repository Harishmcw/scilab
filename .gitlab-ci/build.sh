#!/usr/bin/env bash
#
# Scilab ( http://www.scilab.org/ ) - This file is part of Scilab
# Copyright (C) 2022 - Dassault Systèmes S.E. - Clément DAVID
#
#
# Builder script for building linux version.
#
# NOTE: log all commands to LOG_PATH to avoid hitting Gitlab log limit
# NOTE: nproc is used to limit memory usage


echo "defined variables"
echo "    CI_PROJECT_DIR:        $CI_PROJECT_DIR"
echo "    ARCH:                  $ARCH"
echo "    SCI_VERSION_STRING:    $SCI_VERSION_STRING"
echo "    CI_COMMIT_SHORT_SHA:   $CI_COMMIT_SHORT_SHA"
echo "    SCI_VERSION_TIMESTAMP: $SCI_VERSION_TIMESTAMP"
echo "    BRANCH:                $BRANCH"
echo ""

ARTIFACT_PATH=$(pwd)
LOG_PATH=$ARTIFACT_PATH/$SCI_VERSION_STRING
[ ! -d "$LOG_PATH" ] && mkdir "$LOG_PATH"

# remove already installed prerequirement
git clean -fxd scilab/java scilab/lib scilab/thirdparty scilab/usr scilab/modules/tclsci/tcl
rm -f scilab/svn-info.txt scilab/version.txt
rm -f prereq.tar.xz

OVERRIDE_THIRDPARTY=0
TMP_DIR=/tmp
if [ "$CI" ]; then
	echo -e "\e[0Ksection_start:$(date +%s):cleanup[collapsed=true]\r\e[0KCleaning $CI_PROJECT_DIR"

	# Remove logs folder and scilab archive older than 3 days
	find . -name "scilab-*" -mtime +3 -exec rm -rf {} + || true
	# Remove prerequirements archive older than 3 days
	find . -name "prerequirements-*" -mtime +3 -delete || true
	echo -e "\e[0Ksection_end:$(date +%s):cleanup\r\e[0K"

	# setup build path in RAM
	echo -e "\e[0Ksection_start:$(date +%s):tmpfs[collapsed=true]\r\e[0KSetup tmpfs"

	cp -r scilab /tmpfs
	cd /tmpfs
	# need more RAM
	# TMP_DIR=/tmpfs/tmp
	# mkdir ${TMP_DIR}
	echo -e "\e[0Ksection_end:$(date +%s):tmpfs\r\e[0K"
fi

# checkout pre-requirements
echo -e "\e[0Ksection_start:$(date +%s):prerequirements[collapsed=true]\r\e[0KGetting prerequirements"

# custom build for this commit or tag
mv -f "${ARTIFACT_PATH}/prerequirements-${SCI_VERSION_STRING}.bin.${ARCH}.tar.xz" "prereq.tar.xz" || true
if [ ! -f "prereq.tar.xz" ]; then
	# custom build for this branch
	cp -a "${ARTIFACT_PATH}/prerequirements-scilab-branch-${BRANCH}.bin.${ARCH}.tar.xz" "prereq.tar.xz" || true
fi
if [ ! -f "prereq.tar.xz" ]; then
	# download prebuild for the MR branch
	curl -Lk -o "prereq.tar.xz" "https://oos.eu-west-2.outscale.com/scilab-releases-dev/prerequirements/prerequirements-scilab-branch-${CI_MERGE_REQUEST_SOURCE_BRANCH_NAME}.bin.${ARCH}.tar.xz"
	xz -qt "prereq.tar.xz" &>/dev/null || rm -f "prereq.tar.xz"
fi
if [ ! -f "prereq.tar.xz" ]; then
	# download prebuild for the target branch
	curl -Lk -o "prereq.tar.xz" "https://oos.eu-west-2.outscale.com/scilab-releases-dev/prerequirements/prerequirements-scilab-branch-${BRANCH}.bin.${ARCH}.tar.xz"
	xz -qt "prereq.tar.xz" &>/dev/null || rm -f "prereq.tar.xz"
	OVERRIDE_THIRDPARTY=1
fi
if [ ! -f "prereq.tar.xz" ]; then
	# fallback to the default branch
	curl -Lk -o "prereq.tar.xz" "https://oos.eu-west-2.outscale.com/scilab-releases-dev/prerequirements/prerequirements-scilab-branch-${CI_DEFAULT_BRANCH}.bin.${ARCH}.tar.xz"
	xz -qt "prereq.tar.xz" &>/dev/null || rm -f "prereq.tar.xz"
	OVERRIDE_THIRDPARTY=1
fi
if [ ! -f "prereq.tar.xz" ]; then
	# fallback to the default branch main
	curl -Lk -o "prereq.tar.xz" "https://oos.eu-west-2.outscale.com/scilab-releases-dev/prerequirements/prerequirements-scilab-branch-main.bin.${ARCH}.tar.xz"
	xz -qt "prereq.tar.xz" &>/dev/null || rm -f "prereq.tar.xz"
	OVERRIDE_THIRDPARTY=1
fi

# extract prereq
tar -xvf prereq.tar.xz -C scilab >"${LOG_PATH}/build_prereq_${CI_COMMIT_SHORT_SHA}.log" || exit 1
# display svn revision
cat scilab/svn-info.txt || cat scilab/version.txt || exit 1
echo -e "\e[0Ksection_end:$(date +%s):prerequirements\r\e[0K"

# patch thirdparty JARs on WIP Merge-Request
if [ "$OVERRIDE_THIRDPARTY" -ne 0 ]; then
	curl -Lk -o "thirdparty.zip" "https://oos.eu-west-2.outscale.com/scilab-releases-dev/prerequirements-sources/thirdparty-scilab-branch-${CI_MERGE_REQUEST_SOURCE_BRANCH_NAME}.zip"
	unzip -qt "thirdparty.zip" || rm -f "thirdparty.zip"
fi
if [ -f "thirdparty.zip" ]; then
	rm -rf scilab/thirdparty/
	mkdir scilab/thirdparty/
	unzip -o thirdparty.zip -d scilab/thirdparty/
fi

# patch version numbers
sed -i \
 -e "s/SCI_VERSION_STRING .*/SCI_VERSION_STRING \"${SCI_VERSION_STRING}\"/" \
 -e "s/SCI_VERSION_WIDE_STRING .*/SCI_VERSION_WIDE_STRING L\"${SCI_VERSION_STRING}\"/" \
 -e "s/SCI_VERSION_REVISION .*/SCI_VERSION_REVISION \"${CI_COMMIT_SHA}\"/" \
 -e "s/SCI_VERSION_TIMESTAMP .*/SCI_VERSION_TIMESTAMP ${SCI_VERSION_TIMESTAMP}/" \
 scilab/modules/core/includes/version.h.in
echo SCIVERSION="${SCI_VERSION_STRING}" > scilab/Version.incl

# predefined env
CCACHE_DIR="${CI_PROJECT_DIR}/ccache"
export CCACHE_DIR
LD_LIBRARY_PATH="$LD_LIBRARY_PATH:$(pwd)/scilab/usr/lib/"
export LD_LIBRARY_PATH

# configure (with reconfigure for up to date info)
echo -e "\e[0Ksection_start:$(date +%s):configure[collapsed=true]\r\e[0KConfigure"
cd scilab || exit 1
./configure --prefix='' | tee -a "${LOG_PATH}/build_configure_${CI_COMMIT_SHORT_SHA}.log"
CONFIGURE_STATUS="${PIPESTATUS[0]}"
cp -a config.log "${LOG_PATH}/build_config.log_${CI_COMMIT_SHORT_SHA}.log"
if [ "${CONFIGURE_STATUS}" -ne 0 ]; then
	exit "${CONFIGURE_STATUS}"
fi
echo -e "\e[0Ksection_end:$(date +%s):configure\r\e[0K"

# make
echo -e "\e[0Ksection_start:$(date +%s):make\r\e[0KMake"
make --jobs="$(nproc)" all &>>"${LOG_PATH}/build_make_${CI_COMMIT_SHORT_SHA}.log" ||(tail --lines=100 "${LOG_PATH}/build_make_${CI_COMMIT_SHORT_SHA}.log"; exit 1)
make doc &>"${LOG_PATH}/build_doc_${CI_COMMIT_SHORT_SHA}.log" ||(tail --lines=100 "${LOG_PATH}/build_doc_${CI_COMMIT_SHORT_SHA}.log"; exit 1)
make doc-inline &>"${LOG_PATH}/build_help_${CI_COMMIT_SHORT_SHA}.log" ||(tail --lines=100 "${LOG_PATH}/build_help_${CI_COMMIT_SHORT_SHA}.log"; exit 1)
echo -e "\e[0Ksection_end:$(date +%s):make\r\e[0K"

# install to tmpdir
echo -e "\e[0Ksection_start:$(date +%s):install\r\e[0KInstall"
make install DESTDIR="${TMP_DIR}/${SCI_VERSION_STRING}" &>>"${LOG_PATH}/build_install_${CI_COMMIT_SHORT_SHA}.log" ||(tail --lines=100 "${LOG_PATH}/build_install_${CI_COMMIT_SHORT_SHA}.log"; exit 1)
echo -e "\e[0Ksection_end:$(date +%s):install\r\e[0K"

echo -e "\e[0Ksection_start:$(date +%s):patch[collapsed=true]\r\e[0KPatch binary"
# copy extra files
cp -a ACKNOWLEDGEMENTS "${TMP_DIR}/${SCI_VERSION_STRING}/"
cp -a CHANGES.md "${TMP_DIR}/${SCI_VERSION_STRING}/"
cp -a COPYING "${TMP_DIR}/${SCI_VERSION_STRING}/"
cp -a README.md "${TMP_DIR}/${SCI_VERSION_STRING}/"

# copy thirdparties
cp -a lib/thirdparty "${TMP_DIR}/${SCI_VERSION_STRING}/lib/"
cp -r include/* "${TMP_DIR}/${SCI_VERSION_STRING}/include/"
cp -a thirdparty "${TMP_DIR}/${SCI_VERSION_STRING}/"
cp -r java/jre/ "${TMP_DIR}/${SCI_VERSION_STRING}/thirdparty/java"
cp -a modules/tclsci/tcl "${TMP_DIR}/${SCI_VERSION_STRING}/share/scilab/modules/tclsci/"

# copy gcc libs from docker customs build gcc if available
cp -a /usr/local/lib/libsci*  "${TMP_DIR}/${SCI_VERSION_STRING}/lib/thirdparty/redist"

# Update the classpath
sed -i "s#$(pwd)#\$SCILAB/../../#g" "${TMP_DIR}/${SCI_VERSION_STRING}/share/scilab/etc/classpath.xml"

# Update the rpath and ELF NEEDED
cd "${TMP_DIR}/${SCI_VERSION_STRING}/" || exit 1
export PATH="${CI_PROJECT_DIR}/scilab/usr/bin/:$PATH"

# shellcheck disable=SC2016
patchelf --set-rpath '$ORIGIN:$ORIGIN/../lib/scilab:$ORIGIN/../lib/thirdparty:$ORIGIN/../lib/thirdparty/redist' \
	bin/scilab-cli-bin bin/scilab-bin
# shellcheck disable=SC2016
find lib/scilab/*.so* -type f -exec patchelf \
	--set-rpath '$ORIGIN:$ORIGIN/../thirdparty:$ORIGIN/../thirdparty/redist' \
	{} \;

echo -e "\e[0Ksection_end:$(date +%s):patch\r\e[0K"

cd "${ARTIFACT_PATH}"

# package as a tar xz file
echo -e "\e[0Ksection_start:$(date +%s):package\r\e[0KPackage"
XZ_OPT="-9T0" && [ "${CI_PIPELINE_SOURCE}" = "merge_request_event" ] && XZ_OPT="-0T0"
export XZ_OPT
tar -cJf "${SCI_VERSION_STRING}.bin.${ARCH}.tar.xz" -C "${TMP_DIR}" "${SCI_VERSION_STRING}"

echo -e "\e[0Ksection_end:$(date +%s):package\r\e[0K"

# error if artifact does not exist
du -h "${SCI_VERSION_STRING}.bin.${ARCH}.tar.xz"
ccache -s

