# Iot5g Tee Lab

This repository contains a quick guide and supporting resources for running the Trusted Execution Environment scenario in a simulated device (using Qemu) in the context of the TEE lab.

## Prerequisites

Some [prerequisites](https://optee.readthedocs.io/en/latest/building/prerequisites.html#prerequisites) are necesary for building and running the environment. To install them, in Debian-based systems (e.g. Ubuntu), you can run:
```
DEBIAN_FRONTEND=noninteractive
apt update && apt upgrade -y
apt install -y \
    adb \
    acpica-tools \
    autoconf \
    automake \
    bc \
    bison \
    build-essential \
    ccache \
    cpio \
    cscope \
    curl \
    device-tree-compiler \
    e2tools \
    expect \
    fastboot \
    flex \
    ftp-upload \
    gdisk \
    git \
    libattr1-dev \
    libcap-ng-dev \
    libfdt-dev \
    libftdi-dev \
    libglib2.0-dev \
    libgmp3-dev \
    libhidapi-dev \
    libmpc-dev \
    libncurses5-dev \
    libpixman-1-dev \
    libslirp-dev \
    libssl-dev \
    libtool \
    libusb-1.0-0-dev \
    make \
    mtools \
    netcat-openbsd \
    ninja-build \
    python3-cryptography \
    python3-pip \
    python3-pyelftools \
    python3-serial \
    python3-venv \
    python-is-python3 \
    rsync \
    swig \
    unzip \
    uuid-dev \
    wget \
    xdg-utils \
    xterm \
    xz-utils \
    zlib1g-dev
```


**Note**: Some of them might be already installed in your system, this command will not replace them. In some cases, such as Python, specific versions are needed (Python 3.11+), see [Common issues and fixes ](#Common-issues-and-fixes) section.

The following command is also necessary to install Android repo (just a python script, not the whole SDK):
```
curl https://storage.googleapis.com/git-repo-downloads/repo > /bin/repo && chmod a+x /bin/repo
```

## Build and run

### OP-TEE code
To retrieve the [OP-TEE](https://optee.readthedocs.io/en/latest/) code, the *repo* program is used. We will use the version for Qemu-based emulation of an Arm_v8 device, and the stable release 4.4.0 of OP-TEE, as in the following commands:

```
mkdir <optee-dir>
cd <optee-dir>
repo init -u https://github.com/OP-TEE/manifest.git -m qemu_v8.xml -b 4.4.0 && repo sync -j$(nproc)
```

### Toolchain
This step is also only needed once to build the toolchains that will be used for compilation of the source code to be flashed into the emulated device:
```
cd <optee-dir>/build
make -j$(nproc) toolchains
```

### Build and run
You can build (and check proper configuration of the build) through:
```
cd <optee-dir>/build
make -j$(nproc) check
```

**Note**: First build will be very slow, it is recommended to install *ccache* (already included in the prerequisites) to vastly reduce build time in subsequent runs.

The project can be run with (this will re-compile things as necessary):
```
cd <optee-dir>/build
make run
```

It is also possible to simply launch the emulated device with the existing code with:
```
cd <optee-dir>/build
make run-only
```

In both cases, you should expect the terminal to show the Qemu prompt, and two Qemu windows to appear, one for the *Normal world* and one for the *Secure world* of the device. To boot-up the emulated device, you can execute in the Qemu prompt:
```
(qemu) c
```
Then, you can interact with the normal world as a normal Linux (**Note** The built Linux-based kernel is **very** barebones, and will have limited functionality). You can login with the user *root* without password, and start executin commands. For instance, you can launch an example client app that will call a Trusted application (*see* the logs in the Normal and Secure world) with:
```
optee_example_hello_world
```

## Useful tools for execution
### Sharing files 
A simple way to share files between the host and the emulated device is to enable the *mount* of the hosts filesystem within the emulated device. To do so, you can enable the *QEMU_VIRTFS_AUTOMOUNT* environment variable for the build and execution, i.e.:
```
QEMU_VIRTFS_AUTOMOUNT=y make run
```

In this way, you will be able to access the root folder of the optee proyect (\<optee-dir\>) from the */mnt/host* folder in the emulated device

### Profiling
To get execution times for the trusted applications you can use the following methods:
- Normal C timing solutions (e.g. using Time.h) will work (with the usual limitations in terms of accuracy and what is actually being measured).
- [Ftrace](https://optee.readthedocs.io/en/latest/debug/ftrace.html) will provide reduced insights on the execution time  of the TA (at the operation level, e.g. OpenSession or EntryPoint)
- [Gprof](https://optee.readthedocs.io/en/latest/debug/gprof.html)**NOTE:** Gprof implementation is bugged for the qemuv8 version of OP-TEE in the specific version being used in the project (it will return proper function calls but only NaN for the timing measurements). Gprof is a profiling application for C applications with good accuracy and granularity.

For the execution of these tools you can follow the linked guides. In general, you will be interested in using *CFG_FTRACE_SUPPORT=y*, *CFG_TA_MCOUNT=y* and *CFG_FTRACE_BUF_SIZE=XXXX* for using the solution.

## Common issues and fixes

### Python version issue
For the proper execution of the building process, Python3.11+ is needed. Otherwise, you will find an issue with related to Tomli "found no usable tomli, please install it". Simply upgrade to Python3.11+ (and remember to reinstall as needed the Python extensions such as *python3-pyelftools*) and run the build process normally.

### Path issue (*WSL*)
When building or executing commands, you might find they fail because of TAB (spacing) characters in PATH. The fix is simply to modify PATH to remove the offending strings. The script "run-pathfixes.sh" script lets you run a desired command while temporarily fixing the path with spacing characters issues (and unsetting LD_LIBRARY_PATH variable):
```
./run-pathfixes.sh "<desired-command>"
```
or
```
sh run-pathfixes.sh "<desired-command>"
```

### LD_LIBRARY_PATH issue 
When trying to build, you might find the following issue:
```
You have the current working directory in LD_LIBRARY_PATH this doesn`t work
```

You can fix this by unsetting this variable:
```
unset LD_LIBRARY_PATH
```

The script "run-pathfixes.sh" script lets you run a desired command while temporarily unsetting this variable and fixing the path with spacing characters issues:
```
./run-pathfixes.sh "<desired-command>"
```
or
```
sh run-pathfixes.sh "<desired-command>"
```

### aarch<32/64>-linux-gnu-<command> not found
Toolchains must be in the path for executing this command (e.g., in symbolize.py script). Modify PATH variable (not necessarily in a permanent way) to add toolchain as needed:
```
export PATH=<optee-dir>/toolchains/aarch64/bin:$PATH
```
The script "run-toolchainsinpath.sh" script lets you run a desired command while temporarily adding the toolchains to the PATH (**Note** You need to modify the script to put the correct \<optee-dir\> path):
```
./run-toolchainsinpath.sh "<desired-command>"
```
or
```
sh run-toolchainsinpath.sh "<desired-command>"
```

### Command/executable X not found
Check the execution of the prerequisites installation command, as some packages may not have been properly installed. E.g., this has been noticed for *flex* or *python3-venv*.

## Authors and acknowledgment
Jesús García Rodríguez authored this repository. Special thanks to José Manuel Merlos Espín and Julio Díez de Revenga Sánchez for their help in setting up the scenario.

## License
The project is intended for courses in FIUM's Master in Cybersecurity, and free to use and distribute (pending to add Apache 2.0 license). The OP-TEE code referenced is free to use and distribute under BSD 2-Clause/GPLv2 license.