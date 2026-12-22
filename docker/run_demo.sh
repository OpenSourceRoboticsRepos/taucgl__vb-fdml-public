#!/usr/bin/env bash
# Chooses the OpenCL device and starts the experiment. The library always takes the first OpenCL platform,
# so only one platform is made visible.
set -eo pipefail
if [ -z "$DEVICE" ]; then
  if ldconfig -p | grep -q libnvidia-opencl.so.1; then DEVICE=gpu; else DEVICE=cpu; fi
fi
if [ "$DEVICE" = gpu ]; then vendor=nvidia.icd; else vendor=pocl.icd; fi
export DEVICE OCL_ICD_VENDORS="/etc/OpenCL/vendors/$vendor"
if [ "$DEVICE" = cpu ]; then VARIANT=zeroed; fi
export VARIANT="${VARIANT:-upstream}"
if [ "$VARIANT" = zeroed ]; then lib=/opt/vb-fdml-zeroed; else lib=/opt/vb-fdml; fi
export PYTHONPATH="$lib/build/libs/vbfdmlpy:$PYTHONPATH"
echo "[demo] library build: $VARIANT"
echo "[demo] OpenCL devices ($DEVICE):"
clinfo -l
exec python3 "$(dirname "$0")/table1.py"
