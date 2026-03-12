# Execute module test for a module named %TEST%

export INSTALL_DIR=${CI_PROJECT_DIR}/../../../../scilab-${ARCH}/${SCI_VERSION_STRING}/install
export SCIHOME=${CI_PROJECT_DIR}/../../../../scilab-${ARCH}/${SCI_VERSION_STRING}/scihome/${SCI_VERSION_STRING}-${TEST}-${CI_CONCURRENT_ID}
export LOG_PATH=${SCI_VERSION_STRING}/${ARCH}-macos

# Create log folder
if [ ! -d "$LOG_PATH" ]; then
  mkdir -p "$LOG_PATH"
fi

# can happen in case of retrying a job
if [ -d "$SCIHOME" ]; then
  rmdir "$SCIHOME"
fi
mkdir -p "$SCIHOME"

# check if scilab exists
if [ ! -f "${INSTALL_DIR}/${SCI_VERSION_STRING}.app/Contents/bin/scilab" ]; then
  echo "${INSTALL_DIR}/${SCI_VERSION_STRING}.app/Contents/bin/scilab does not exist."
  exit 1
fi

echo -e "\e[0Ksection_start:$(date +%s):test\r\e[0KTesting $TEST"
${INSTALL_DIR}/${SCI_VERSION_STRING}.app/Contents/bin/scilab -nw -quit -e 'test_run("'"${TEST}"'",[],[],"'"${LOG_PATH}/${TEST}.xml"'")'
echo -e "\e[0Ksection_end:$(date +%s):test\r\e[0K"

# fail without xml report
du -h "${LOG_PATH}/${TEST}.xml"
