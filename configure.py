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
            Object("static/main.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/dll_loader.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/bezier.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/sprite_keyframe.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/sprite_anim.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/text.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/model.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/screen_fade.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/sound_system.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/card_work.c"),
            Object("static/load_queue.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/objinit.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/stadium_lights.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/sub.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/character.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/anim.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/lookat.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/particle.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/spani_default.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/sprt_sizes.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/physics.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/uitexture.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/mcard_tasks.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/challenge_roster.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/orderchange.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/perf_meter.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/match_options_menu.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/message_box.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/character_effects.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/effect_anim_dust.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/character_model_parts.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/effect_puff.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/effect_footstep.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/char_select.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/actor_fade.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/cameras.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/menu_screens.c"),
            Object("static/game_rules_menu.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/pause_sprites.c"),
            Object("static/order_change_screen.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/static_80062578.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/model_effect_events.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/model_bone_flip.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/ground_contact.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/mb_subfunc.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/boot_screens.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/record_scores.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/challenge_missions.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/mission_tables.c"),
            Object("static/dvdsys.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/bitmap_font.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/graphic.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/dvd_stream.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/pad_read.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/mcard.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/heap.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/movie.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/movie_stream.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/look_at_matrix.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/sound.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/task_queue.c", extra_cflags=["-cpp_exceptions on"]),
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
            Object("static/aram_stack.c", extra_cflags=["-cpp_exceptions on"]),
            Object("static/lzss_reader.c", extra_cflags=["-cpp_exceptions on"]),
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
            Object("C3/actor/actorObject.c"),
            Object("C3/shadow_state.c", mw_version="GC/2.6"),
            Object("C3/SKNControl.c"),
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
            Object("game/module_main.c"),
            Object("game/stadium_load.c"),
            Object("game/stadium_collision.c"),
            Object("game/spline.c"),
            Object("game/stadium_render.c"),
            Object("game/ball_physics.c"),
            Object("game/game_batter.c"),
            Object("game/game_camera.c"),
            Object("game/ai_parameters.c"),
            Object("game/ai_game.c"),
            Object("game/batter_ai.c"),
            Object("game/pitcher_ai.c"),
            Object("game/cutscene_tasks.c"),
            Object("game/cutscene.c"),
            Object("game/rep_A78.c"),
            Object("game/fielding.c"),
            Object("game/play_call_queue.c"),
            Object("game/game_loop.c"),
            Object("game/gameplay_tables.c"),
            Object("game/game_flow.c"),
            Object("game/play_motion.c"),
            Object("game/ball_effects.c"),
            Object("game/field_sprites.c"),
            Object("game/game_effects.c"),
            Object("game/fielder_models.c"),
            Object("game/game_scene.c"),
            Object("game/runner_model.c"),
            Object("game/pad_input.c"),
            Object("game/player_parameters.c"),
            Object("game/player_constants.c"),
            Object("game/pitcher.c"),
            Object("game/match_stats.c"),
            Object("game/replay.c"),
            Object("game/baserunning.c"),
            Object("game/m_sound.c"),
            Object("game/hud_outs.c"),
            Object("game/hud_live_ball.c"),
            Object("game/hud_elements.c"),
            Object("game/pause_menu_sprites.c"),
            Object("game/hud_at_bat.c"),
            Object("game/play_result.c"),
            Object("game/game_math.c", extra_cflags=["-inline deferred,auto", "-fp_contract on"]),
            Object("game/fielder_with_ball.c"),
            Object("game/game_pause_menu.c"),
            Object("game/practice_batting_fielding.c"),
            Object("game/practice_menu.c"),
            Object("game/practice_instruction_end.c"),
            Object("game/practice_mode.c"),
            Object("game/practice_select.c"),
            Object("game/practice_running.c"),
            Object("game/field_geometry.c"),
            Object("game/stadium_tables.c"),
            Object("game/stadium_objects.c"),
            Object("game/stadium_effects.c"),
            Object("game/star_swing_fx.c"),
            Object("game/sta_c1.c"),
            Object("game/sprite_burst_fx.c"),
            Object("game/sta_c0.c"),
            Object("game/pitch_charge_fx.c"),
            Object("game/pitch_trail_fx.c"),
            Object("game/stadium_star_pickup.c"),
            Object("game/sta_c2.c"),
            Object("game/toy_field.c"),
            Object("game/minigame_models.c"),
            Object("game/sta_c3.c"),
            Object("game/sta_c6.c"),
            Object("game/toy_field_hud.c"),
            Object("game/sta_c5.c"),
            Object("game/sta_c4.c"),
            Object("game/camera.c"),
            Object("game/minigame_flow.c"),
            Object("game/bobomb_derby.c"),
            Object("game/wall_ball.c"),
            Object("game/minigame_prop_models.c"),
            Object("game/minigame_hud.c"),
            Object("game/barrel_batter.c"),
            Object("game/star_dash.c"),
            Object("game/chain_chomp_sprint.c"),
            Object("game/piranha_panic.c"),
            Object("game/minigame_fx.c"),
            Object("game/practice_hud.c"),
            Object("game/practice_free.c"),
            Object("game/pitch_fx.c"),
            Object("game/additive_quad_fx.c"),
            Object("game/end_game_hud.c"),
            Object("game/ball_trail_fx.c"),
            Object("game/ball_impact_fx.c"),
            Object("game/winner_spotlight.c"),
            Object("game/star_mission_events.c"),
            Object("game/star_missions.c"),
            Object("game/practice_model_load.c"),
            Object("game/fielding_effects.c"),
            Object("game/overhead_effects.c"),
            Object("game/kinoko.c"),
            Object("game/ground_puff.c"),
            Object("game/stadium_scoreboard.c"),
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
            Object("menus/menus_main.c"),
            Object("menus/rep_0060.c"),
            Object("menus/rep_00B0.c"),
            Object("menus/rep_0100.c"),
            Object("menus/rep_0150.c"),
            Object("menus/menu_sound.c"),
            Object("menus/yd_step.c"),
            Object("menus/mode_select.c"),
            Object("menus/rep_02C8.c"),
            Object("menus/team_roster_select.c"),
            Object("menus/stadium_select.c"),
            Object("menus/rep_03E8.c"),
            Object("menus/captain_select.c"),
            Object("menus/captain_select_input.c"),
            Object("menus/team_select_models.c"),
            Object("menus/return_from_game.c"),
            Object("menus/map_data.c"),
            Object("menus/rep_0640.c"),
            Object("menus/rep_0690.c"),
            Object("menus/rep_06E0.c"),
            Object("menus/challenge_map_enter.c"),
            Object("menus/challenge_map.c"),
            Object("menus/menu_movie.c"),
            Object("menus/challenge_tasks.c"),
            Object("menus/menu_script.c"),
            Object("menus/rep_08E8.c"),
            Object("menus/menu_dialog.c"),
            Object("menus/challenge_save.c"),
            Object("menus/catalog_menu.c"),
            Object("menus/records_menu.c"),
            Object("menus/map_walkers.c"),
            Object("menus/pregame_panels.c"),
            Object("menus/level_select_panels.c"),
            Object("menus/progressive_scan_prompt.c"),
            Object("menus/rep_0D40.c"),
            Object("menus/rep_0D90.c"),
            Object("menus/menu_view.c"),
            Object("menus/challenge_save_panels.c"),
            Object("menus/menu_models.c"),
            Object("menus/title_screen.c"),
            Object("menus/map_props.c"),
            Object("menus/work.c"),
            Object("menus/menu_camera.c"),
            Object("menus/options_panel.c"),
        ]
    ),
    Rel(
        "challenge",
        [
            Object("challenge/test_menu.c"),
            Object("challenge/stage_test_collision.c"),
            Object("challenge/stage_test.c"),
            Object("challenge/sprite_anim_test.c"),
            Object("challenge/sound_test.c"),
            Object("challenge/motion_viewer.c"),
            Object("challenge/model_test.c"),
            Object("challenge/debug_test_screens.c"),
            Object("challenge/anim_clip_slots.c"),
            Object("challenge/debug_camera.c"),
            Object("challenge/fx_editor.c"),
            Object("challenge/movie_test.c"),
            Object("challenge/rigid_body_test.c"),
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
