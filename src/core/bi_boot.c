/*
 * Boot / runtime initialisation.
 *
 * The EE needs a few IOP modules before the pad driver works. Old and new
 * PS2SDK releases ship them under different rom0 names, so both are tried.
 */
#include <stdio.h>
#include <kernel.h>
#include <sifrpc.h>
#include <loadfile.h>

#include "bi_boot.h"

BiBootStatus bi_boot_status;

static int load_first_module(const char *const *paths, int count)
{
    int i;
    for (i = 0; i < count; i++) {
        int id = SifLoadModule(paths[i], 0, NULL);
        if (id >= 0) {
            printf("boot: loaded %s (id %d)\n", paths[i], id);
            return 1;
        }
    }
    printf("boot: could not load %s\n", paths[0]);
    return 0;
}

int bi_boot_init(void)
{
    static const char *const sio2man_paths[] = {"rom0:XSIO2MAN", "rom0:SIO2MAN"};
    static const char *const padman_paths[] = {"rom0:XPADMAN", "rom0:PADMAN"};

    SifInitRpc(0);
    bi_boot_status.rpc_ok = 1;

    SifLoadFileInit();
    bi_boot_status.fileio_ok = 1;

    bi_boot_status.sio2man_ok = load_first_module(
        sio2man_paths, (int)(sizeof(sio2man_paths) / sizeof(sio2man_paths[0])));
    bi_boot_status.padman_ok = load_first_module(
        padman_paths, (int)(sizeof(padman_paths) / sizeof(padman_paths[0])));

    return bi_boot_ready() ? 0 : -1;
}

int bi_boot_ready(void)
{
    return bi_boot_status.rpc_ok && bi_boot_status.fileio_ok &&
           bi_boot_status.sio2man_ok && bi_boot_status.padman_ok;
}
