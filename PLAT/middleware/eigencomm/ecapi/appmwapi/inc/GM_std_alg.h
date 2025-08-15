#ifndef _GM_STD_ALG_H_
#define _GM_STD_ALG_H_
//ALG INIT
#include <stdio.h>
#include <string.h>

#define uint8 unsigned char
#define uint16 unsigned short
#define uint32 unsigned int
#define int8  char
#define int16  short
#define int32  int


#define SM9_PARAM_FORMAT_G1			0x01
#define SM9_PARAM_FORMAT_G2			0x02
#define SM9_PARAM_FORMAT_SG1		0x04
#define SM9_PARAM_FORMAT_SG2		0x08
#define SM9_PARAM_FORMAT_TPP		0x10

int32 dev_write(uint32 fd,uint8*data,uint32 dlen);
int32 dev_read(uint32 fd,uint8*data,uint32 dlen);


//ALG INIT
uint8 ibc_alg_init(
		uint8 ptype,
		int8 *pwd,
		uint8 *id,
		uint16 idLen,
		uint8 paramType,
		uint8 *param,
		uint16 paramLen,
		uint8 *privateKey,
		uint16 prkLen
);


//key import 
/**
  * @brief  import key of sm9 or ecs.
  * @param  type: key type, fd: 0,key : sm9 key, klen: key length,flag: preserve
  * @retval success:0,filed:1
  */

int32 import_key_dev(
   uint8 type, 
   uint16 fd,
   uint8 *key,
   uint16 klen,
   uint16 flag
);


//enc

uint8 ibc_enc_dev(
   uint8 *rid,
   uint16 idlen,
   uint8 *msg,
   uint32 mlen,
   uint8 *cipher,
   uint32 *clen,
   uint8 *pubkey,
   uint32 klen,
   uint16 pfd
);


//dec
uint8 ibc_dec_dev(
	 uint8 ptype,
   uint8 *cipher,
   uint32 clen,
   uint8 *msg,
   uint32 *mlen,
   uint16 pfd,
   uint16 sfd

);


//sign


uint8 ibc_sign_dev(
	 uint8 ptype,
   uint8	*msg,
   uint16 mlen,
   uint8	*sign,
   uint16 *slen,
   uint16 pfd,
   uint16 sfd,
	 uint8 op

);


//verify

uint8 ibc_verify_dev(
	 uint8 ptype,
   uint8 *sid,
   uint32 idlen,
   uint8 *sign,
   uint16 slen,
   uint8 *msg,
   uint16 mlen,
   uint16 pfd

);
	
#endif
