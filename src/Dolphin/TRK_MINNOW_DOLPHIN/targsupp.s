.include "macros.inc"

.section .text, "ax"
.balign 16

# MetroTRK handles the trap and returns the file operation's result in r3.
# The four entry points share one aligned block and are eight bytes apart.
.macro trk_file_op name
    .fn \name, global
        twi 31, r0, 0
        blr
    .endfn \name
.endm

trk_file_op TRKAccessFile
trk_file_op TRKOpenFile
trk_file_op TRKCloseFile
trk_file_op TRKPositionFile
