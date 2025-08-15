#ifndef _SM2_H_
#define _SM2_H_

#define int8	char
#define int16	short
#define int32	int
#define uint8	unsigned char
#define uint16	unsigned short
#define uint32	unsigned int

#define SM2_ECS_IBS_TVAR_MEM_SIZE	(400)		//26*32 is used for ecs_sm2 verify
#define SM2_ECS_IBS_PARAM_MEM_SIZE			292	


void xlib_init(void);

void sm2_init_param_ex(
	void *gm, 
	uint16 gize, 
	void *pm,
	uint16 psize
);

uint8 sm2_load_pubkey(
	uint8 *data,
	uint16 n
);

uint8 sm2_load_prvkey(
	uint8 *data,
	uint16 n,
	uint16 flag
);

uint8 sm2_gen_key_pair(
	uint8 skey[32],
	uint8 *pkey,
	uint16 *plen,
	uint8 pc
);


uint8 sm2_enc(
	uint16 kop,
	uint8 *plaintext,
	uint16 plen, 
	uint8 *ciphertext, 
	uint16 *clen
);

uint8 sm2_dec(
	uint8 *ciphertext, 
	uint16 clen,
	uint8 *plaintext, 
	uint16 *plen 
);
#endif
