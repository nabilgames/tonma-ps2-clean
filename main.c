#include <kernel.h>
#include <sifrpc.h>
#include <loadfile.h>
#include <iopcontrol.h>
#include <sbv_patches.h>

int main(int argc, char *argv[])
{
    SifInitRpc(0);

    // Réinitialisation propre de l'IOP et application des correctifs SBV
    while (!SifIopReset("", 0)) {};
    while (!SifIopSync()) {};
    SifInitRpc(0);
    sbv_patch_enable_lmb();
    sbv_patch_disable_prefix_check();

    // Arguments passés directement au core RetroArch officiel :
    // argv[0] = chemin de l'exécutable du core
    // argv[1] = chemin de la ROM arcade sur l'ISO
    char *exec_args[2];
    exec_args[0] = "cdrom0:\\CORE.ELF;1";
    exec_args[1] = "cdrom0:\\ROMS\\LOHT.ZIP";

    // Lancement direct de CORE.ELF avec la ROM en paramètre (sans menu)
    LoadExecPS2("cdrom0:\\CORE.ELF;1", 2, exec_args);

    return 0;
}
