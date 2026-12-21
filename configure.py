#!/usr/bin/env python3

###
# Generates build files for the project.
# This file also includes the project configuration,
# such as compiler flags and the source files for each library.
#
# Usage:
#   python3 configure.py
#   ninja
#
# Append --help to see available options.
###

import argparse
import sys
from pathlib import Path
from typing import Any, Dict, List

from tools.project import (
    Object,
    ProjectConfig,
    calculate_progress,
    generate_build,
    is_windows,
)

# Game versions
DEFAULT_VERSION = 0
VERSIONS = [
    "GYQE01",  # 0
    "US_DEMO",  # 1
    "JP_DEMO",  # 2
]

parser = argparse.ArgumentParser()
parser.add_argument(
    "mode",
    choices=["configure", "progress"],
    default="configure",
    help="script mode (default: configure)",
    nargs="?",
)
parser.add_argument(
    "-v",
    "--version",
    choices=VERSIONS,
    type=str.upper,
    default=VERSIONS[DEFAULT_VERSION],
    help="version to build",
)
parser.add_argument(
    "--build-dir",
    metavar="DIR",
    type=Path,
    default=Path("build"),
    help="base build directory (default: build)",
)
parser.add_argument(
    "--binutils",
    metavar="BINARY",
    type=Path,
    help="path to binutils (optional)",
)
parser.add_argument(
    "--compilers",
    metavar="DIR",
    type=Path,
    help="path to compilers (optional)",
)
parser.add_argument(
    "--map",
    action="store_true",
    help="generate map file(s)",
)
parser.add_argument(
    "--debug",
    action="store_true",
    help="build with debug info (non-matching)",
)
if not is_windows():
    parser.add_argument(
        "--wrapper",
        metavar="BINARY",
        type=Path,
        help="path to wibo or wine (optional)",
    )
parser.add_argument(
    "--dtk",
    metavar="BINARY | DIR",
    type=Path,
    help="path to decomp-toolkit binary or source (optional)",
)
parser.add_argument(
    "--objdiff",
    metavar="BINARY | DIR",
    type=Path,
    help="path to objdiff-cli binary or source (optional)",
)
parser.add_argument(
    "--sjiswrap",
    metavar="EXE",
    type=Path,
    help="path to sjiswrap.exe (optional)",
)
parser.add_argument(
    "--ninja",
    metavar="BINARY",
    type=Path,
    help="path to ninja binary (optional)"
)
parser.add_argument(
    "--non-matching",
    dest="non_matching",
    action="store_true",
    help="build modded binaries without the original hash check",
)
parser.add_argument(
    "--warn",
    dest="warn",
    type=str,
    choices=["all", "off", "error"],
    help="how to handle warnings",
)
parser.add_argument(
    "--no-progress",
    dest="progress",
    action="store_false",
    help="disable progress calculation",
)
args = parser.parse_args()

config = ProjectConfig()
config.version = str(args.version)
version_num = VERSIONS.index(config.version)

# Apply arguments
config.build_dir = args.build_dir
config.dtk_path = args.dtk
config.objdiff_path = args.objdiff
config.binutils_path = args.binutils
config.compilers_path = args.compilers
config.generate_map = args.map
config.non_matching = args.non_matching
config.sjiswrap_path = args.sjiswrap
config.ninja_path = args.ninja
config.progress = args.progress
if not is_windows():
    config.wrapper = args.wrapper
# Assembly overrides in asm/ are optional for modded builds.
if not config.non_matching:
    config.asm_dir = None

# Tool versions
config.binutils_tag = "2.42-1"
config.compilers_tag = "20250812"
config.dtk_tag = "v1.7.1"
config.objdiff_tag = "v3.4.0"
config.sjiswrap_tag = "v1.2.2"
config.wibo_tag = "1.0.0-beta.5"

# Project
config.config_path = Path("config") / config.version / "config.yml"
config.check_sha_path = Path("config") / config.version / "build.sha1"
config.custom_build_rules = [
    {
        "name": "musyx_tables",
        "command": "$python $in $out",
        "description": "GENERATE $out",
    },
]
config.custom_build_steps = {
    "pre-compile": [
        {
            "rule": "musyx_tables",
            "inputs": "tools/musyx_tables.py",
            "outputs": config.out_path() / "include" / "musyx_tables.inc",
        },
    ],
}
config.asflags = [
    "-mgekko",
    "--strip-local-absolute",
    "-I include",
    f"-I build/{config.version}/include",
    f"--defsym BUILD_VERSION={version_num}",
]
config.ldflags = [
    "-fp hardware",
    "-nodefaults",
]
if args.debug:
    config.ldflags.append("-g")
if args.map:
    config.ldflags.append("-mapunused")

# Base compiler flags
cflags_base = [
    "-proc gekko",
    "-nodefaults",
    "-Cpp_exceptions off",
    "-RTTI off",
    "-fp hard",
    "-fp_contract on",
    "-O4,p",
    "-maxerrors 1",
    "-enum int",
    "-inline auto",
    "-str reuse,readonly",
    "-nosyspath",
    "-use_lmw_stmw on",
    "-sdata 8",
    "-sdata2 8",
    "-DVERNUM={version_num}",
    "-i include",
    "-i include/stl"
]

# Debug flags
if args.debug:
    cflags_base.extend(["-sym on", "-DDEBUG=1"])
else:
    cflags_base.append("-DNDEBUG=1")

# Warning flags
if args.warn == "all":
    cflags_base.append("-W all")
elif args.warn == "off":
    cflags_base.append("-W off")
elif args.warn == "error":
    cflags_base.append("-W error")

# Metrowerks library flags
cflags_runtime = [
    *cflags_base,
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-gccinc",
    "-common off",
    "-inline auto",
]

# REL flags
cflags_rel = [
    *cflags_base,
    "-sdata 0",
    "-sdata2 0",
    "-O4,p",
    "-sym on",
    "-inline deferred",
    "-requireprotos",
    "-fp_contract on",
]

config.linker_version = "GC/1.3.2"


# Helper function for Dolphin libraries
def DolphinLib(lib_name: str, objects: List[Object], flags: list[str] = cflags_base, extra_cflags: list[str] = []) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.2.5n",
        "cflags": flags + extra_cflags,
        "objects": objects,
    }

def RuntimeLib(lib_name:str, objects:List[object], flags :list[str]= cflags_base, extra_cflags:list[str]=[]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/2.6",
        "cflags": flags + extra_cflags,
        "objects": objects,
    }
def MusyxLib(lib_name:str, objects:List[object], flags :list[str]= cflags_base, extra_cflags:list[str]=[]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.3.2",
        "cflags": flags + extra_cflags,
        "objects": objects,
    }
def DebuggerLib(lib_name:str, objects:List[object], flags :list[str]= cflags_base, extra_cflags:list[str]=[]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.2.5",
        "cflags": flags + extra_cflags,
        "objects": objects,
    }
def TRKLib(lib_name:str, objects:List[object], flags :list[str]= cflags_base, extra_cflags:list[str]=[]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/2.6",
        "cflags": flags + extra_cflags,
        "objects": objects,
    }

# Helper function for REL script objects
def Rel(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/2.6",
        "cflags": cflags_rel,
        "objects": objects,
    }

# Only the demo layouts still need objects from the original files.
config.allow_extracted_objects = config.version in ("US_DEMO", "JP_DEMO")
config.libs = [
    RuntimeLib(
        "Runtime",
        [
            Object("Dolphin/Runtime/__va_arg.c"),
            Object("Dolphin/Runtime/global_destructor_chain.c"),
            Object("Dolphin/Runtime/runtime.c"),
            Object("Dolphin/Runtime/__init_cpp_exceptions.cpp"),
            Object("Dolphin/Runtime/Gecko_ExceptionPPC.cp",
                extra_cflags=["-inline deferred", "-Cpp_exceptions on"],
            ),
            Object("Dolphin/Runtime/GCN_mem_alloc.c"),
            Object("Dolphin/Runtime/__mem.c",
                   extra_cflags=["-inline deferred"]),
        ],
    ),
    RuntimeLib(
        "MSL_C",
        [
            Object("Dolphin/MSL_C/PPC_EABI/abort_exit.c"),
            Object("Dolphin/MSL_C/MSL_Common/alloc.c"),
            Object("Dolphin/MSL_C/MSL_Common/ansi_files.c"),
            Object("Dolphin/MSL_C/MSL_Common_Embedded/ansi_fp.c",
                   extra_cflags=["-inline deferred", "-str pool"],
            ),
            Object("Dolphin/MSL_C/MSL_Common/buffer_io.c"),
            Object("Dolphin/MSL_C/PPC_EABI/critical_regions.gamecube.c"),
            Object("Dolphin/MSL_C/MSL_Common/ctype.c"),
            Object("Dolphin/MSL_C/MSL_Common/direct_io.c"),
            Object("Dolphin/MSL_C/MSL_Common/errno.c"),
            Object("Dolphin/MSL_C/MSL_Common/file_io.c"),
            Object("Dolphin/MSL_C/MSL_Common/FILE_POS.c"),
            Object("Dolphin/MSL_C/MSL_Common/mbstring.c",
                   extra_cflags=["-inline noauto,deferred"],
            ),
            Object("Dolphin/MSL_C/MSL_Common/mem.c"),
            Object("Dolphin/MSL_C/MSL_Common/mem_funcs.c"),
            Object("Dolphin/MSL_C/MSL_Common/misc_io.c"),
            Object("Dolphin/MSL_C/MSL_Common/printf.c",
                   extra_cflags=["-inline deferred", "-str pool"],
            ),
            Object("Dolphin/MSL_C/MSL_Common/rand.c"),
            Object("Dolphin/MSL_C/MSL_Common/float.c"),
            Object("Dolphin/MSL_C/MSL_Common/string.c"),
            Object("Dolphin/MSL_C/MSL_Common/wchar_io.c"),
            Object("Dolphin/MSL_C/PPC_EABI/uart_console_io_gcn.c"),
            Object("Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_acos.c"),
            Object("Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_asin.c"),
            Object("Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_atan2.c"),
            Object("Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_fmod.c"),
            Object("Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_pow.c"),
            Object("Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_rem_pio2.c"),
            Object("Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/k_cos.c"),
            Object("Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/k_rem_pio2.c"),
            Object("Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/k_sin.c"),
            Object("Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/k_tan.c"),
            Object("Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_atan.c"),
            Object("Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_copysign.c"),
            Object("Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_cos.c"),
            Object("Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_floor.c"),
            Object("Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_frexp.c"),
            Object("Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_ldexp.c"),
            Object("Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_modf.c"),
            Object("Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_sin.c"),
            Object("Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_tan.c"),
            Object("Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/w_acos.c"),
            Object("Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/w_asin.c"),
            Object("Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/w_atan2.c"),
            Object("Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/w_fmod.c"),
            Object("Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/w_pow.c"),
            Object("Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_sqrt.c"),
            Object("Dolphin/MSL_C/PPC_EABI/math_ppc.c"),
        ],
        extra_cflags=["-inline deferred"]
    ),
    DolphinLib(
        "base",
        [
            Object("Dolphin/base/PPCArch.c"),
        ],
    ),
    DolphinLib(
        "OS",
        [
            Object("Dolphin/os/OS.c"),
            Object("Dolphin/os/OSAlarm.c"),
            Object("Dolphin/os/OSAlloc.c"),
            Object("Dolphin/os/OSArena.c"),
            Object("Dolphin/os/OSAudioSystem.c"),
            Object("Dolphin/os/OSCache.c"),
            Object("Dolphin/os/OSContext.c"),
            Object("Dolphin/os/OSError.c"),
            Object("Dolphin/os/OSExec.c"),
            Object("Dolphin/os/OSFont.c"),
            Object("Dolphin/os/OSInterrupt.c"),
            Object("Dolphin/os/OSLink.c"),
            Object("Dolphin/os/OSMemory.c"),
            Object("Dolphin/os/OSMessage.c"),
            Object("Dolphin/os/OSMutex.c"),
            Object("Dolphin/os/OSReboot.c"),
            Object("Dolphin/os/OSReset.c"),
            Object("Dolphin/os/OSResetSW.c"),
            Object("Dolphin/os/OSRtc.c"),
            Object("Dolphin/os/OSSemaphore.c"),
            Object("Dolphin/os/OSSync.c"),
            Object("Dolphin/os/OSThread.c"),
            Object("Dolphin/os/OSTime.c"),
            Object("Dolphin/os/__start.c"),
            Object("Dolphin/os/__ppc_eabi_init.cpp"),
        ],
        extra_cflags=["-str noreadonly", "-sym on"]
    ),
    DolphinLib(
        "db",
        [
            Object("Dolphin/db/db.c")
        ],
        extra_cflags=["-str noreadonly"]
    ),
    DolphinLib(
        "mtx",
        [
            Object("Dolphin/mtx/mtx.c"),
            Object("Dolphin/mtx/mtxvec.c"),
            Object("Dolphin/mtx/mtx44.c"),
            Object("Dolphin/mtx/mtx44vec.c"),
            Object("Dolphin/mtx/vec.c"),
            Object("Dolphin/mtx/quat.c"),
            Object("Dolphin/mtx/psmtx.c"),
        ],
        extra_cflags=["-fp_contract off"]
    ),
    DolphinLib(
        "dvd",
        [
            Object("Dolphin/dvd/dvdlow.c"),
            Object("Dolphin/dvd/dvdfs.c"),
            Object("Dolphin/dvd/dvd.c"),
            Object("Dolphin/dvd/dvdqueue.c"),
            Object("Dolphin/dvd/dvderror.c"),
            Object("Dolphin/dvd/dvdidutils.c"),
            Object("Dolphin/dvd/dvdfatal.c"),
            Object("Dolphin/dvd/fstload.c"),
        ],
        extra_cflags=["-str noreadonly"]
    ),
    DolphinLib(
        "vi",
        [
            Object("Dolphin/vi/vi.c")
        ],
        extra_cflags=["-str noreadonly"]
    ),
    DolphinLib(
        "pad",
        [
            Object("Dolphin/pad/Padclamp.c"),
            Object("Dolphin/pad/Pad.c"),
        ],
        extra_cflags=["-str noreadonly"]
    ),
    DolphinLib(
        "ai",
        [
            Object("Dolphin/ai/ai.c"),
        ],
        extra_cflags=["-str noreadonly"]
    ),
    DolphinLib(
        "ar",
        [
            Object("Dolphin/ar/ar.c"),
            Object("Dolphin/ar/arq.c"),
        ],
        extra_cflags=["-str noreadonly"]
    ),
    DolphinLib(
        "dsp",
        [
            Object("Dolphin/dsp/dsp.c"),
            Object("Dolphin/dsp/dsp_debug.c"),
            Object("Dolphin/dsp/dsp_task.c"),
        ],
        extra_cflags=["-str noreadonly"]
    ),
    DolphinLib(
        "card",
        [
            Object("Dolphin/card/CARDBios.c"),
            Object("Dolphin/card/CARDUnlock.c"),
            Object("Dolphin/card/CARDRdwr.c"),
            Object("Dolphin/card/CARDBlock.c"),
            Object("Dolphin/card/CARDDir.c"),
            Object("Dolphin/card/CARDCheck.c"),
            Object("Dolphin/card/CARDMount.c"),
            Object("Dolphin/card/CARDFormat.c"),
            Object("Dolphin/card/CARDOpen.c"),
            Object("Dolphin/card/CARDCreate.c"),
            Object("Dolphin/card/CARDRead.c"),
            Object("Dolphin/card/CARDWrite.c"),
            Object("Dolphin/card/CARDDelete.c"),
            Object("Dolphin/card/CARDStat.c"),
            Object("Dolphin/card/CARDStatEx.c"),
            Object("Dolphin/card/CARDNet.c"),
        ],
        extra_cflags=["-str noreadonly"]
    ),
    
    DolphinLib(
        "gx",
        [
            Object("Dolphin/gx/GXInit.c"),
            Object("Dolphin/gx/GXFifo.c"),
            Object("Dolphin/gx/GXAttr.c"),
            Object("Dolphin/gx/GXMisc.c"),
            Object("Dolphin/gx/GXGeometry.c"),
            Object("Dolphin/gx/GXFrameBuf.c"),
            Object("Dolphin/gx/GXLight.c"),
            Object("Dolphin/gx/GXTexture.c"),
            Object("Dolphin/gx/GXBump.c"),
            Object("Dolphin/gx/GXTev.c"),
            Object("Dolphin/gx/GXPixel.c"),
            Object("Dolphin/gx/GXDraw.c"),
            Object("Dolphin/gx/GXDisplayList.c"),
            Object("Dolphin/gx/GXTransform.c"),
            Object("Dolphin/gx/GXPerf.c"),
        ],
        extra_cflags=["-common off", "-str noreadonly", "-fp_contract off"]
    ),
    DolphinLib(
        "charPipeline",
        [
            Object("charPipeline/texPalette.c"),
            Object("charPipeline/structures/List.c"),
            Object("charPipeline/structures/dolphinString.c"),
            Object("charPipeline/structures/Tree.c"),
        ],
    ),
    TRKLib(
        "TRK",
        [
            Object("Dolphin/TRK_MINNOW_DOLPHIN/mainloop.c"),
            Object("Dolphin/TRK_MINNOW_DOLPHIN/nubevent.c"),
            Object("Dolphin/TRK_MINNOW_DOLPHIN/nubinit.c"),
            Object("Dolphin/TRK_MINNOW_DOLPHIN/msg.c"),
            Object("Dolphin/TRK_MINNOW_DOLPHIN/msgbuf.c"),
            Object("Dolphin/TRK_MINNOW_DOLPHIN/serpoll.c",
                   extra_cflags=["-inline deferred", "-sdata 8"]),
            Object("Dolphin/TRK_MINNOW_DOLPHIN/usr_put.c"),
            Object("Dolphin/TRK_MINNOW_DOLPHIN/dispatch.c"),
            Object("Dolphin/TRK_MINNOW_DOLPHIN/msghndlr.c"),
            Object("Dolphin/TRK_MINNOW_DOLPHIN/support.c"),
            Object("Dolphin/TRK_MINNOW_DOLPHIN/mutex_TRK.c"),
            Object("Dolphin/TRK_MINNOW_DOLPHIN/notify.c"),
            Object("Dolphin/TRK_MINNOW_DOLPHIN/flush_cache.c"),
            Object("Dolphin/TRK_MINNOW_DOLPHIN/mem_TRK.c"),
            Object("Dolphin/TRK_MINNOW_DOLPHIN/targimpl.c"),
            Object("Dolphin/TRK_MINNOW_DOLPHIN/targsupp.s"),
            Object("Dolphin/TRK_MINNOW_DOLPHIN/mpc_7xx_603e.c"),
            Object("Dolphin/TRK_MINNOW_DOLPHIN/__exception.s"),
            Object("Dolphin/TRK_MINNOW_DOLPHIN/dolphin_trk.c"),
            Object("Dolphin/TRK_MINNOW_DOLPHIN/main_TRK.c"),
            Object("Dolphin/TRK_MINNOW_DOLPHIN/dolphin_trk_glue.c"),
            Object("Dolphin/TRK_MINNOW_DOLPHIN/targcont.c"),
            Object("Dolphin/TRK_MINNOW_DOLPHIN/target_options.c"),
            Object("Dolphin/TRK_MINNOW_DOLPHIN/mslsupp.c"),
            Object("Dolphin/TRK_MINNOW_DOLPHIN/UDP_stubs.c"),
            Object("Dolphin/TRK_MINNOW_DOLPHIN/ddh/main.c",
                   extra_cflags=["-inline deferred", "-sdata 8"]),
            Object("Dolphin/TRK_MINNOW_DOLPHIN/CircleBuffer.c"),
            Object("Dolphin/TRK_MINNOW_DOLPHIN/gdev/main.c",
                   extra_cflags=["-inline deferred", "-sdata 8"]),
            Object("Dolphin/TRK_MINNOW_DOLPHIN/MWTRACE.c"),
            Object("Dolphin/TRK_MINNOW_DOLPHIN/MWCriticalSection_gc.cpp"),
        ],
        extra_cflags=["-inline deferred", "-sdata 0", "-sdata2 0"]
    ),
    DolphinLib(
        "amcstubs",
        [
            Object("Dolphin/amcstubs/AmcExi2Stubs.c"),
        ]
    ),
    DolphinLib(
        "odenotstub",
        [
            Object("Dolphin/odenotstub/odenotstub.c"),
        ]
    ),
    DebuggerLib(
        "OdemuExi2",
        [
            Object("Dolphin/OdemuExi2/DebuggerDriver.c"),
        ]
    ),
    DolphinLib(
        "gd",
        [
            Object("Dolphin/gd/GDBase.c"),
            Object("Dolphin/gd/GDPixel.c"),
            Object("Dolphin/gd/GDTev.c"),
            Object("Dolphin/gd/GDTexture.c"),
        ]
    ),
    DolphinLib(
        "exi",
        [
            Object("Dolphin/exi/EXIBios.c"),
            Object("Dolphin/exi/EXIUart.c"),
        ],
        extra_cflags=["-str noreadonly"]
    ),
    DolphinLib(
        "si",
        [
            Object("Dolphin/si/SIBios.c"),
            Object("Dolphin/si/SISamplingRate.c"),
        ],
        extra_cflags=["-str noreadonly"]
    ),
    {
        "lib": "static",
        "mw_version": "GC/2.6",
        "cflags": cflags_base + ["-O4,p", "-sym on", "-inline deferred"],
        "objects": [
            Object("static/game_defaults.c"),
            Object("static/static_80008E00.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_800096DC.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_80009E94.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_8000A0AC.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_8000BA3C.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_8000F150.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/model.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_8001FE00.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_80021188.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/card_work.c"),
            Object("static/static_80021AC8.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/objinit.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_80023B90.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/sub.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/character.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/anim.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/lookat.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/particle.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/spani_default.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/sprt_sizes.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/physics.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/uitexture.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_8003A2EC.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_8004157C.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/orderchange.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_80048C14.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_80048EB8.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_8004A1BC.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_8004AC00.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_8004B284.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_8004B6EC.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_8004C094.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_8004C5F8.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_8004C9FC.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_800521B0.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_8005268C.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/menu_screens.c"),
            Object("static/static_800531D0.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/pause_sprites.c"),
            Object("static/static_80056AE4.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_80062578.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_80062BE4.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_80063028.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_800638CC.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/mb_subfunc.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_80069A68.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_8006C100.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_8006C48C.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/mission_tables.c"),
            Object("static/dvdsys.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_800A7AD8.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/graphic.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_800A8518.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_800A94C4.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/mcard.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_800ACF14.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/movie.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/movie_stream.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_800B0724.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/sound.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_800B0A14.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/sprt.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/pause_menu.c"),
            Object("static/team_setup.c"),
            Object("static/player_stats.c"),
            Object("static/roster.c"),
            Object("static/save_state.c"),
            Object("static/display_state.c"),
            # The four bytes after the scene lights are in .bss.
            Object("static/model_work.c", extra_cflags=["-sdata 0"]),
            Object("static/spani_work.c"),
            Object("static/menu_work.c"),
            Object("static/selection_state.c"),
            Object("static/io_work.c"),
            Object("static/pad_state.c"),
            Object("static/runtime_work.c"),
        ],
    },
    {
        "lib": "unk",
        "mw_version": "GC/2.6",
        "cflags": cflags_base + ["-O4,p", "-sym on"],
        "objects": [
            Object("Unknown/File_0x800a6304.c", extra_cflags=["-cpp_exceptions on"]),
            Object("Unknown/File_0x800a64e0.c", extra_cflags=["-cpp_exceptions on"]),
        ],
    },
    {
        "lib": "C3",
        "mw_version": "GC/1.3.2",
        "cflags": cflags_base + ["-O4,p", "-sym on", "-cpp_exceptions on"],
        "objects": [
            Object("C3/actor/act.c", extra_cflags=["-inline deferred"]),
            Object("C3/actor/actorAnim.c", extra_cflags=["-inline deferred"]),
            Object("C3/anim/animBank.c", extra_cflags=["-inline deferred"]),
            Object("C3/anim/animPipe.c", extra_cflags=["-inline deferred"]),
            Object("C3/actor/boneAnim.c", extra_cflags=["-inline deferred"]),
            Object("C3/frustum.c", extra_cflags=["-inline deferred"]),
            Object("C3/control/control.c", extra_cflags=["-inline deferred"]),
            Object("C3/geoPalette/DisplayObject.c", mw_version="GC/2.6"),
            Object("C3/geoPalette/normalTable.c"),
            Object("C3/light/light.c"),
            Object("C3/static_800BD478.c"),
            Object("C3/static_800BDE8C.c", mw_version="GC/2.6"),
            Object("C3/static_800BF074.c"),
        ],
    },
    MusyxLib(
        "musyx",
        [
            Object("Musyx/seq.c"),
            Object("Musyx/synth.c"),
            Object("Musyx/seq_api.c"),
            Object("Musyx/snd_synthapi.c"),
            Object("Musyx/stream.c"),
            Object("Musyx/synthdata.c"),
            Object("Musyx/synthmacros.c"),
            Object("Musyx/synthvoice.c"),
            Object("Musyx/synth_ac.c"),
            Object("Musyx/synth_dbtab.c", extra_cflags=[f"-i {config.out_path()}/include"]),
            Object("Musyx/synth_adsr.c"),
            Object("Musyx/synth_vsamples.c"),
            Object("Musyx/s_data.c"),
            Object("Musyx/hw_dspctrl.c"),
            Object("Musyx/hw_volconv.c"),
            Object("Musyx/snd3d.c"),
            Object("Musyx/snd_init.c"),
            Object("Musyx/snd_math.c"),
            Object("Musyx/snd_midictrl.c"),
            Object("Musyx/snd_service.c"),
            Object("Musyx/hardware.c"),
            Object("Musyx/hw_aramdma.c"),
            Object("Musyx/hw_dolphin.c"),
            Object("Musyx/hw_memory.c"),
            Object("Musyx/reverb_fx.c"),
            Object("Musyx/dsp_slave.s"),
            Object("Musyx/reverb.c"),
            Object("Musyx/chorus_fx.c"),
        ],
        flags=[
            "-proc gekko",
            "-nodefaults",
            "-Cpp_exceptions off",
            "-RTTI off",
            "-fp hard",
            "-fp_contract on",
            "-O4,p",
            "-maxerrors 1",
            "-enum int",
            "-inline auto",
            "-str reuse",
            "-nosyspath",
            "-i include",
            "-i include/stl",
            f"-DVERSION={version_num}",
            "-DNONMATCHING=0",],
        extra_cflags=["-str reuse,pool,readonly",
                      "-fp_contract off", 
                      "-use_lmw_stmw off"]
    ),
    DebuggerLib(
        "hvqm4",
        [
            Object("HVQM4/hvqm4audio.c", extra_cflags=["-inline noauto"]),
            Object("HVQM4/hvqm4dec.c", extra_cflags=["-inline noauto"]),
        ],
    ),
    Rel(
        "game",
        [
            Object("game/rep_0.c"),
            Object("game/rep_60.c"),
            Object("game/rep_D0.c"),
            Object("game/rep_140.c"),
            Object("game/rep_1C0.c"),
            Object("game/rep_540.c"),
            Object("game/game_batter.c"),
            Object("game/rep_720.c"),
            Object("game/ai_parameters.c"),
            Object("game/rep_868.c"),
            Object("game/rep_8C8.c"),
            Object("game/rep_940.c"),
            Object("game/rep_9B0.c"),
            Object("game/rep_A00.c"),
            Object("game/rep_A78.c"),
            Object("game/rep_AC8.c"),
            Object("game/rep_CC8.c"),
            Object("game/rep_D18.c"),
            Object("game/rep_D68.c"),
            Object("game/rep_DB8.c"),
            Object("game/rep_E08.c"),
            Object("game/rep_EA0.c"),
            Object("game/field_sprites.c"),
            Object("game/rep_F80.c"),
            Object("game/rep_FE0.c"),
            Object("game/rep_1038.c"),
            Object("game/rep_1090.c"),
            Object("game/rep_10E8.c"),
            Object("game/player_parameters.c"),
            Object("game/rep_1188.c"),
            Object("game/rep_1200.c"),
            Object("game/rep_12D0.c"),
            Object("game/rep_1330.c"),
            Object("game/rep_13B8.c"),
            Object("game/m_sound.c"),
            Object("game/rep_1610.c"),
            Object("game/rep_1668.c"),
            Object("game/rep_16B8.c"),
            Object("game/rep_1720.c"),
            Object("game/rep_1770.c"),
            Object("game/rep_17E0.c"),
            Object("game/rep_1838.c", extra_cflags=["-inline deferred,auto", "-fp_contract on"]),
            Object("game/rep_18E8.c"),
            Object("game/rep_1A80.c"),
            Object("game/rep_1AD0.c"),
            Object("game/rep_1B20.c"),
            Object("game/rep_1B70.c"),
            Object("game/rep_1BC8.c"),
            Object("game/rep_1C18.c"),
            Object("game/rep_1C68.c"),
            Object("game/rep_1CB8.c"),
            Object("game/stadium_tables.c"),
            Object("game/rep_1D58.c"),
            Object("game/rep_1E08.c"),
            Object("game/rep_1F58.c"),
            Object("game/rep_1FD8.c"),
            Object("game/rep_21F8.c"),
            Object("game/sta_c0.c"),
            Object("game/rep_2308.c"),
            Object("game/rep_2390.c"),
            Object("game/rep_23E8.c"),
            Object("game/sta_c2.c"),
            Object("game/rep_28A8.c"),
            Object("game/rep_2940.c"),
            Object("game/rep_2998.c"),
            Object("game/sta_c6.c"),
            Object("game/rep_2BF8.c"),
            Object("game/sta_c5.c"),
            Object("game/sta_c4.c"),
            Object("game/rep_3090.c"),
            Object("game/rep_31A0.c"),
            Object("game/rep_31F0.c"),
            Object("game/rep_3290.c"),
            Object("game/rep_3310.c"),
            Object("game/rep_3448.c"),
            Object("game/rep_34B0.c"),
            Object("game/rep_3520.c"),
            Object("game/rep_36D8.c"),
            Object("game/rep_37A8.c"),
            Object("game/rep_3880.c"),
            Object("game/rep_3A48.c"),
            Object("game/rep_3A98.c"),
            Object("game/rep_3AE8.c"),
            Object("game/rep_3B70.c"),
            Object("game/rep_3BD8.c"),
            Object("game/rep_3C28.c"),
            Object("game/rep_3C80.c"),
            Object("game/rep_3CE0.c"),
            Object("game/rep_3D50.c"),
            Object("game/rep_3DA8.c"),
            Object("game/rep_3E00.c"),
            Object("game/rep_3E58.c"),
            Object("game/rep_3F60.c"),
            Object("game/kinoko.c"),
            Object("game/rep_4090.c"),
            Object("game/rep_4138.c"),
            Object("game/replay_state.c"),
            Object("game/play_state.c"),
            Object("game/animation_state.c"),
            Object("game/controls.c"),
            Object("game/match_state.c"),
            Object("game/mode_state.c"),
        ]
    ),
    Rel(
        "menus",
        [
            Object("menus/rep_0010.c"),
            Object("menus/rep_0060.c"),
            Object("menus/rep_00B0.c"),
            Object("menus/rep_0100.c"),
            Object("menus/rep_0150.c"),
            Object("menus/rep_01A0.c"),
            Object("menus/rep_0200.c"),
            Object("menus/rep_0278.c"),
            Object("menus/rep_02C8.c"),
            Object("menus/rep_0318.c"),
            Object("menus/rep_0398.c"),
            Object("menus/rep_03E8.c"),
            Object("menus/rep_0438.c"),
            Object("menus/rep_04B0.c"),
            Object("menus/rep_0568.c"),
            Object("menus/rep_05F0.c"),
            Object("menus/map_data.c"),
            Object("menus/rep_0640.c"),
            Object("menus/rep_0690.c"),
            Object("menus/rep_06E0.c"),
            Object("menus/rep_0730.c"),
            Object("menus/rep_0788.c"),
            Object("menus/rep_07F0.c"),
            Object("menus/rep_0840.c"),
            Object("menus/rep_0898.c"),
            Object("menus/rep_08E8.c"),
            Object("menus/rep_09B8.c"),
            Object("menus/rep_0A08.c"),
            Object("menus/rep_0A58.c"),
            Object("menus/rep_0AB0.c"),
            Object("menus/rep_0B08.c"),
            Object("menus/rep_0C50.c"),
            Object("menus/rep_0CA0.c"),
            Object("menus/rep_0CF0.c"),
            Object("menus/rep_0D40.c"),
            Object("menus/rep_0D90.c"),
            Object("menus/rep_0DE0.c"),
            Object("menus/rep_0F10.c"),
            Object("menus/rep_0F60.c"),
            Object("menus/rep_0FD8.c"),
            Object("menus/rep_1028.c"),
            Object("menus/work.c"),
            Object("menus/rep_10C0.c"),
            Object("menus/rep_11C0.c"),
        ]
    ),
    Rel(
        "challenge",
        [
            Object("challenge/rep_0010.c"),
            Object("challenge/rep_00B0.c"),
            Object("challenge/rep_0138.c"),
            Object("challenge/rep_0250.c"),
            Object("challenge/rep_02A8.c"),
            Object("challenge/rep_0610.c"),
            Object("challenge/rep_74A0.c"),
            Object("challenge/rep_7730.c"),
            Object("challenge/rep_7920.c"),
            Object("challenge/rep_7978.c"),
            Object("challenge/rep_7A28.c"),
            Object("challenge/rep_7BA0.c"),
            Object("challenge/rep_7BF0.c"),
            Object("challenge/work.c"),
        ]
    ),
]

# RELs retain unused functions and data.
config.rel_strip_partial = False

# Report the main executable and each REL separately.
config.progress_each_module = True
config.progress_modules = False

if args.mode == "configure":
    # Write build.ninja and objdiff.json
    generate_build(config)
elif args.mode == "progress":
    # Print progress information
    calculate_progress(config)
else:
    sys.exit("Unknown mode: " + args.mode)
