#include <kernel.h>
#include <sifrpc.h>
#include <loadfile.h>
#include <sbv_patches.h>
#include <iopcontrol.h>
#include <stdio.h>
#include <string.h>

static void init_ps2(void)
{
    SifInitRpc(0);
    while (!SifIopReset("", 0)) {}
    while (!SifIopSync()) {}
    SifInitRpc(0);
    sbv_patch_enable_lmb();
    sbv_patch_disable_prefix_check();
    SifLoadFileInit();
}

int main(int argc, char *argv[])
{
    char *args[2];

    (void)argc;
    (void)argv;

    init_ps2();
    SifExitIopHeap();
    SifLoadFileExit();
    SifExitRpc();

    args[0] = "cdrom0:\\CORE.ELF;1";
    args[1] = "cdrom0:\\ROMS\\LOHT.ZIP;1";

    LoadExecPS2("cdrom0:\\CORE.ELF;1", 2, args);

    return 0;
}
