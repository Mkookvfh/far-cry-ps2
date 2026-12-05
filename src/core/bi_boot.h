/*
 * Boot / runtime initialisation (IRX modules, RPC, file IO).
 */
#ifndef BI_BOOT_H
#define BI_BOOT_H

typedef struct {
    int rpc_ok;
    int fileio_ok;
    int sio2man_ok;
    int padman_ok;
} BiBootStatus;

extern BiBootStatus bi_boot_status;

/* Initialises RPC, file IO and the pad driver modules. Returns 0 on success. */
int bi_boot_init(void);

/* 1 when every boot step that the game needs succeeded. */
int bi_boot_ready(void);

#endif /* BI_BOOT_H */
