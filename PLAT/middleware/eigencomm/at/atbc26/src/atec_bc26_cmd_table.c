/******************************************************************************

*(C) Copyright 2018 EIGENCOMM International Ltd.

* All Rights Reserved

******************************************************************************
*  Filename:
*
*  Description:
*
*  History:
*
*  Notes:
*
******************************************************************************/


#include "at_util.h"
#include "atec_bc26_tcpip.h"
#include "atec_bc26_ps.h"

#if defined(FEATURE_MQTT_ENABLE) || defined(FEATURE_MQTT_TLS_ENABLE)
#include "atec_bc26_mqtt.h"
#endif

#ifdef FEATURE_WAKAAMA_ENABLE
#include "atec_bc26_lwm2m.h"
#endif

#ifdef FEATURE_CTWINGV1_5_ENABLE
#include "atec_bc26_ctlwm2m.h"
#include "atec_bc260_ctlwm2m.h"

#endif



//AT+QPING
const static AtValueAttr  attrQPING[] = {
                                        AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
                                        AT_PARAM_ATTR_DEF(AT_MIX_VAL, AT_MUST_VAL),
                                        AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                        AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                        AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL)   };


//AT+QBAND
const static AtValueAttr attrQBAND[] = { AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
//******kt change bug for bc260y 2022-9-15********start****/
#ifdef FEATURE_BC260Y_AT_ENABLE
										 AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
										 AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
#else
										 AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
										 AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
#endif
//******kt change bug for bc260y 2022-9-15********endt****/
										 AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
										 AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
										 AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
										 AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
										 AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
										 AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
										 AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
										 AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
										 AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
										 AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
										 AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
										 AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
										 AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
										 AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
										 AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
										 AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
										 AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
										 AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
										 AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL) };

//AT+QNBIOTRAI
const static AtValueAttr attrQNBIOTRAI[] = { AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL)};

//AT+MGSLEEP
const static AtValueAttr attrMGSLEEP[] = { AT_PARAM_ATTR_DEF(AT_STR_VAL,  AT_MUST_VAL)};


//AT+QSCLK
const static AtValueAttr attrQSCLK[] = { AT_PARAM_ATTR_DEF(AT_DEC_VAL,  AT_MUST_VAL),
                                   AT_PARAM_ATTR_DEF(AT_DEC_VAL,  AT_OPT_VAL)};
//AT&W
const static AtValueAttr attrATW[]  = { AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL)};


//AT+QEDRXCFG
const static AtValueAttr  attrQEDRXCFG[] = {  AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
                                                AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                                AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                                AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL) };

// ******************************  MeiG KT add for BC260Y 2022.09.08  start ******************************
#if defined(FEATURE_BC260Y_AT_ENABLE)
//AT+QSREGENABLE
const static AtValueAttr attrQSREGENABLE[] = { AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL)};
//AT+QDMPCFG
const static AtValueAttr attrQDMPCONFIG[] = { AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
                                               AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                               AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                               AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                               AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL)};

//AT+QDMPCFGEX
const static AtValueAttr attrQDMPCFGEX[] = { AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
											  AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
											  AT_PARAM_ATTR_DEF(AT_MIX_VAL, AT_OPT_VAL),
											  AT_PARAM_ATTR_DEF(AT_MIX_VAL, AT_OPT_VAL),
											  AT_PARAM_ATTR_DEF(AT_MIX_VAL, AT_OPT_VAL),
											  AT_PARAM_ATTR_DEF(AT_MIX_VAL, AT_OPT_VAL)};



#else
//AT+QSREGENABLE
const static AtValueAttr attrQSREGENABLE[] = { AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_MUST_VAL),
                                              AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                              AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL)};
#endif
// ******************************  MeiG KT add for BC260Y 2022.09.01  end ******************************

//AT+QCCLK
const static AtValueAttr attrQCCLK[] = {AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_MUST_VAL)};

//AT+QVBATT
const static AtValueAttr attrQVBATT[] = {AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
                                          AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
                                          AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL)};

//AT+QPOWD
const static AtValueAttr attrQPOWD[] = {AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL)};

//AT+QATWAKEUP
const static AtValueAttr attrQATWAKEUP[] = {AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL)};

//AT+QRST
const static AtValueAttr attrQRST[] = {AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL)};

//AT+QCFG
const static AtValueAttr  attrQCFG[] = { AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_MUST_VAL),
                                  AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL)};


#if defined(FEATURE_MQTT_ENABLE) || defined(FEATURE_MQTT_TLS_ENABLE)
  const static AtValueAttr  attrQMTCFG[] = { AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_MUST_VAL),
                                              AT_PARAM_ATTR_DEF(AT_MIX_VAL, AT_MUST_VAL),
                                              AT_PARAM_ATTR_DEF(AT_MIX_VAL, AT_OPT_VAL),
                                              AT_PARAM_ATTR_DEF(AT_MIX_VAL, AT_OPT_VAL),
                                              AT_PARAM_ATTR_DEF(AT_MIX_VAL, AT_OPT_VAL),
                                              AT_PARAM_ATTR_DEF(AT_MIX_VAL, AT_OPT_VAL),
                                              AT_PARAM_ATTR_DEF(AT_MIX_VAL, AT_OPT_VAL),
                                              AT_PARAM_ATTR_DEF(AT_MIX_VAL, AT_OPT_VAL),
                                              AT_PARAM_ATTR_DEF(AT_MIX_VAL, AT_OPT_VAL),   
                                              AT_PARAM_ATTR_DEF(AT_MIX_VAL, AT_OPT_VAL),   
                                              AT_PARAM_ATTR_DEF(AT_MIX_VAL, AT_OPT_VAL),                                        
                                              AT_PARAM_ATTR_DEF(AT_MIX_VAL, AT_OPT_VAL),
                                              AT_PARAM_ATTR_DEF(AT_MIX_VAL, AT_OPT_VAL),
                                              AT_PARAM_ATTR_DEF(AT_MIX_VAL, AT_OPT_VAL),
                                              AT_PARAM_ATTR_DEF(AT_MIX_VAL, AT_OPT_VAL) };
  
  const static AtValueAttr  attrQMTOPEN[] = { AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
                                               AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_MUST_VAL),
                                               AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL) };
  
  const static AtValueAttr  attrQMTCLOSE[] = { AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL) };
  
  
  const static AtValueAttr  attrQMTCONN[] = { AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
                                               AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                               AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                               AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL) };
  
  
  const static AtValueAttr  attrQMTDISC[] = { AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL) };
  
  const static AtValueAttr  attrQMTSUB[] = { AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
                                              AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
                                              AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_MUST_VAL),
                                              AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL) };
  
  const static AtValueAttr  attrQMTUNS[] = { AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
                                              AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
                                              AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_MUST_VAL) };
  
  const static AtValueAttr  attrQMTPUB[] = { AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
                                              AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
                                              AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
                                              AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
                                              AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_MUST_VAL),
                                              #ifdef FEATURE_BC260Y_AT_ENABLE
											  AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL), 
											  #endif
                                              AT_PARAM_ATTR_DEF(AT_LAST_MIX_STR_VAL, AT_OPT_VAL) };
#endif

#ifdef FEATURE_WAKAAMA_ENABLE

const static AtValueAttr attrQLACFG[] = { AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_MUST_VAL),
                                           AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
                                              };


//AT+LWM2MCREATE
const static AtValueAttr attrCONFIG[] = { 
                                              AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//boot  
                                              AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_MUST_VAL),//server
                                              AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//port                                              
                                              AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_MUST_VAL),//enderpoint
                                              AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//lifetime
                                              AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//security_mode
                                              AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),//pskId
                                              AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL)};//psk



//AT+QLAADDOBJ
const static AtValueAttr attrQLAADDOBJ[] = { 
                                              AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//objectId
                                              AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//instanceid
                                              AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//resourceCount
                                              AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_MUST_VAL)};//resourceList
//AT+QLADELOBJ
const static AtValueAttr attrQLADELOBJ[] = { 
                                              AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL)};//objectid

//AT+QLARDRSP
const static AtValueAttr attrQLARDRSP[] = {    AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//messageid
                                                AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//rusult
                                                AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//objectid
                                                AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//instanceid
                                                AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//resourceid
                                                AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//valuetype
                                                AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//valuelen
                                                AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_MUST_VAL),//value
                                                AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL)};//index
//AT+QLAWRRSP
const static AtValueAttr attrQLAWRRSP[] = { AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//clientid
                                                 AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL)};//result

//AT+QLAEXERSP
const static AtValueAttr attrQLAEXERSP[] = { AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//clientid
                                                   AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL)};//result
//AT+LWM2MNOTIFY
const static AtValueAttr attrQLANOTIFY[] = { 
                                              AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//objectid
                                              AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//instanceid
                                              AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//resourceid
                                              AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//valuetype
                                              AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//valuelen
                                              AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_MUST_VAL),//value
                                              AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//index
                                              AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL)};//ack
//AT+QLAUPDATE
const static AtValueAttr attrQLAUPDATE[] = { AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//clientid
                                              AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL)};//withObj



//AT+QLAOBSRSP
const static AtValueAttr attrQLAOBSRRSP[] = {    AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//messageid
                                                AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//rusult
                                                AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//objectid
                                                AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//instanceid
                                                AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//resourceid
                                                AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//valuetype
                                                AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//valuelen
                                                AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_MUST_VAL),//value
                                                AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL)};//index                                              
#endif



#ifdef FEATURE_CTWINGV1_5_ENABLE

/* AT+QLWSERV */
static AtValueAttr attrQLWSERV[] = { AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_MUST_VAL),//Sever_IP
                                       AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//Port
                                      };//Object_Instance_List

/* AT+QLWCONF */
static AtValueAttr attrQLWCONF[] = {AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_MUST_VAL)}; //set endpoint    

/* AT+QLWADDOBJ */
static AtValueAttr attrQLWADDOBJ[] = { AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//objid
                                        AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//insid
                                        AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//resnum
                                        AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_MUST_VAL)  };//resid
                                        
/* AT+QLWCONF */
static AtValueAttr attrQLWOPEN[] = {AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL)}; //set mode

/* AT+QLWUPDATE */
static AtValueAttr attrQLWUPDATE[] = {AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL)}; //set liftime


/* AT+QLWDATASEND */
static AtValueAttr attrQLWDATASEND[] = { AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL), //obj
                                           AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL), //ins
                                           AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL), //res
                                           AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL), //length
                                           AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_MUST_VAL), //Data
                                            AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_MUST_VAL) };//mode

/* AT+QLWRD */
static AtValueAttr attrQLWRD[] = {AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL)}; //read num


/* AT+QLWCFG */
const static AtValueAttr  attrQLWCFG[] = { AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_MUST_VAL),
                                  AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                  AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL)};

#endif

const static AtValueAttr  attrQGACT[] = { AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
										  AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL) };

const static AtValueAttr  attrQLOCKF[] = {AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
										  AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
										  AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL) ,
										  AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL) ,
									      AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL) };


static AtValueAttr attrQENG[] = {AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL)};

const static AtValueAttr attrQIOPEN[] = {AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
										 AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL ),
										 AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_MUST_VAL),
										 AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_MUST_VAL),
										 AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
										 AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
										 AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
										 AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),};

static AtValueAttr attrQICLOSE[] = {AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL)};

static AtValueAttr attrQISTATE[] = {AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
									AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),};

static AtValueAttr attrQISEND[] = {AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
									AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
									AT_PARAM_ATTR_DEF(AT_LAST_MIX_STR_VAL, AT_OPT_VAL)};


static AtValueAttr attrQISENDEX[] = {AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
									AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
									AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_MUST_VAL),};

static AtValueAttr attrQIDNSGIP[] = {AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
									AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_MUST_VAL),};								


//AT+QIDNSCFG
const static AtValueAttr  attrQIDNSCFG[] = { AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
                                            AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                            AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
                                            AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL)};	

//AT+QNTP
const static AtValueAttr attrQNTP[] = {AT_PARAM_ATTR_DEF(AT_DEC_VAL,	AT_MUST_VAL),
									   AT_PARAM_ATTR_DEF(AT_STR_VAL,	AT_MUST_VAL),//URI or IP
									   AT_PARAM_ATTR_DEF(AT_DEC_VAL,	AT_OPT_VAL), //0~65535
									   AT_PARAM_ATTR_DEF(AT_DEC_VAL,	AT_OPT_VAL)}; // 0 ~ 1

#if 1 // added by LGF 20230609 for N23
//AT+TUESTATS
const static AtValueAttr  attrTUESTATS[] = {AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL)};

//AT+NVSETBAND
const static AtValueAttr attrN23BAND[] = { AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
                                         AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
                                         AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                         AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                         AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                         AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                         AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                         AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                         AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                         AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                         AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                         AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                         AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                         AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                         AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                         AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                         AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                         AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                         AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                         AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),
                                         AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL) };
//AT+ERASLASTREGFREQ
const static AtValueAttr  attrN23ERA[] = {AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL)};

#endif

//AT+QIRD
const static AtValueAttr attrQIRD[] = { AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//socket
										AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL) };//req length

//AT+QISWTMD
const static AtValueAttr attrQISWTMD[] = { AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
										   AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL) };

const static AtValueAttr atttCGDEFCONT[] = { AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_MUST_VAL),
										  	 AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),										  	 
										  	 AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
											 AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL) };

//AT+QICFG
 const static AtValueAttr attrQICFG[] = { AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_MUST_VAL),
										AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),										  
										AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL)
										};

#ifdef FEATURE_BC260Y_AT_ENABLE
const static AtValueAttr attrNCFG[] = { AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
									   AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),										 
									   };
const static AtValueAttr attrNCDPOPEN[] = { AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_MUST_VAL),
									  AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL),										  
									  AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_OPT_VAL),
									  };

static AtValueAttr attrNMGS[] = { AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),//length
                                        AT_PARAM_ATTR_DEF(AT_STR_VAL, AT_MUST_VAL),//data
                                        AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL)};//seq_num		
                                        
static AtValueAttr attrNNMI[] = { AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL)};//Type
static AtValueAttr attrQNBIOTEVENT[] = { AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL),
								AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_MUST_VAL)};//Type
#endif

//AT+QADC
const static AtValueAttr attrQADC[] = {AT_PARAM_ATTR_DEF(AT_DEC_VAL, AT_OPT_VAL)};											 

/******************************************************************************
 ******************************************************************************
 * AT COMMAND TABLE
 ******************************************************************************
******************************************************************************/
#define __AT_BC26_CMD_TABLE_DEFINE__    //just for easy to find this position in SS

const AtCmdPreDefInfo  bc26AtCmdTable[] =
{
        AT_CMD_PRE_DEFINE("+QPING",             nmQPING,               attrQPING,          AT_EXT_PARAM_CMD,    AT_DEFAULT_TIMEOUT_SEC),  			
        AT_CMD_PRE_DEFINE("+QBAND",             nmQBAND,               attrQBAND,          AT_EXT_PARAM_CMD,    AT_DEFAULT_TIMEOUT_SEC), 
        AT_CMD_PRE_DEFINE("+QCCID",             nmQCCID,               NULL,               AT_EXT_PARAM_CMD,    AT_DEFAULT_TIMEOUT_SEC),            
#if 1 // added by LGF 20230609 for N23
		AT_CMD_PRE_DEFINE("+CCID", 			nmQCCID,			   		NULL,			   AT_EXT_PARAM_CMD,	AT_DEFAULT_TIMEOUT_SEC),			
		AT_CMD_PRE_DEFINE("+GMR",			N23_GMR_req,			   	NULL,			   AT_EXT_PARAM_CMD,	AT_DEFAULT_TIMEOUT_SEC),			
		AT_CMD_PRE_DEFINE("+TUESTATS",		N23_TUESTATS_req,			attrTUESTATS,	   AT_EXT_ACT_CMD,	2*AT_DEFAULT_TIMEOUT_SEC),			
		AT_CMD_PRE_DEFINE("+NVSETBAND",		N23_NVSETBAND_req,			attrN23BAND, 		AT_EXT_PARAM_CMD,	(5*AT_DEFAULT_TIMEOUT_SEC)),	//25s
		AT_CMD_PRE_DEFINE("+ERASLASTREGFREQ",   N23_ERA_req,			attrN23ERA,			   AT_EXT_PARAM_CMD,	AT_DEFAULT_TIMEOUT_SEC),			
#endif
		AT_CMD_PRE_DEFINE("+QENG",             	nmQENG,               attrQENG,          AT_EXT_PARAM_CMD,    AT_DEFAULT_TIMEOUT_SEC), 
       // AT_CMD_PRE_DEFINE("+QGACT",             nmQGACT,             NULL,             AT_EXT_PARAM_CMD,    AT_DEFAULT_TIMEOUT_SEC), 
	    AT_CMD_PRE_DEFINE("+QNBIOTRAI",         psQNBIOTRAI,           attrQNBIOTRAI,      AT_EXT_PARAM_CMD,    AT_DEFAULT_TIMEOUT_SEC),
#ifdef FEATURE_BC260Y_AT_ENABLE
		AT_CMD_PRE_DEFINE("+CBC",               BC260Y_CBC,            NULL,              AT_EXT_ACT_CMD,    AT_DEFAULT_TIMEOUT_SEC),
#else 
	#ifdef FEATURE_ATADC_ENABLE
    	AT_CMD_PRE_DEFINE("+CBC",               CBC,                   NULL,              AT_EXT_ACT_CMD,    AT_DEFAULT_TIMEOUT_SEC),
	#endif	
#endif
		//AT+QRELLOCK
		AT_CMD_PRE_DEFINE("+QRELLOCK",			pdevQRELLOCK,		   NULL, 	          AT_EXT_ACT_CMD,    AT_DEFAULT_TIMEOUT_SEC),
		//AT+QSCLK
		AT_CMD_PRE_DEFINE("+QSCLK",            pdevQSCLK,              attrQSCLK,         AT_EXT_PARAM_CMD,  AT_DEFAULT_TIMEOUT_SEC),
		AT_CMD_PRE_DEFINE("&W", 		       gcQATW,				   attrATW,			  AT_BASIC_CMD,	     AT_DEFAULT_TIMEOUT_SEC),
		AT_CMD_PRE_DEFINE("+QEDRXCFG",         mmQEDRXCFG,	           attrQEDRXCFG,      AT_EXT_PARAM_CMD,  AT_DEFAULT_TIMEOUT_SEC),

		AT_CMD_PRE_DEFINE("+QSREGENABLE",		dmQSREGENABLE,		   attrQSREGENABLE,   AT_EXT_PARAM_CMD,	AT_DEFAULT_TIMEOUT_SEC),
// ******************************  MeiG KT add for BC260Y 2022.09.08  start ******************************
#if defined(FEATURE_BC260Y_AT_ENABLE)
		AT_CMD_PRE_DEFINE("+QDMPCFG",			dmPCFG, 			   attrQDMPCONFIG, 	  AT_EXT_PARAM_CMD,    AT_DEFAULT_TIMEOUT_SEC), 
		AT_CMD_PRE_DEFINE("+QDMPCFGEX", 		dmPCFGEX,			   attrQDMPCFGEX,		   AT_EXT_PARAM_CMD,	AT_DEFAULT_TIMEOUT_SEC), 
#endif
// ******************************  MeiG KT add for BC260Y 2022.09.08  end ******************************

 		AT_CMD_PRE_DEFINE("+QCCLK",             mmQCCLK,               attrQCCLK,          AT_EXT_PARAM_CMD,    AT_DEFAULT_TIMEOUT_SEC),         
        AT_CMD_PRE_DEFINE("+QVBATT",            mmQVBATT,              attrQVBATT,          AT_EXT_PARAM_CMD,    AT_DEFAULT_TIMEOUT_SEC),         
        AT_CMD_PRE_DEFINE("+QPOWD",             pdevQPOWD,             attrQPOWD,          AT_EXT_PARAM_CMD,    AT_DEFAULT_TIMEOUT_SEC),         
        AT_CMD_PRE_DEFINE("+QATWAKEUP",         psQATWAKEUP,           attrQATWAKEUP,          AT_EXT_PARAM_CMD,    AT_DEFAULT_TIMEOUT_SEC),         
        AT_CMD_PRE_DEFINE("+QRST",              pdevQRST,              attrQRST,          AT_EXT_PARAM_CMD,    AT_DEFAULT_TIMEOUT_SEC),         
		#ifdef FEATURE_BC260Y_AT_ENABLE
			AT_CMD_PRE_DEFINE("+QCFG",          BC260Y_devQCFG,        attrQCFG,          AT_EXT_PARAM_CMD,    AT_DEFAULT_TIMEOUT_SEC),
		#else
			AT_CMD_PRE_DEFINE("+QCFG",          devQCFG,               attrQCFG,          AT_EXT_PARAM_CMD,    AT_DEFAULT_TIMEOUT_SEC),         
		#endif
        AT_CMD_PRE_DEFINE("+QPLMNS",            mmQPLMNS,              NULL,           AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC),
        AT_CMD_PRE_DEFINE("+QADC",              QADC,                  attrQADC,           AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC),


        
#if defined(FEATURE_MQTT_ENABLE) || defined(FEATURE_MQTT_TLS_ENABLE)
    // Mqtt---mqtt
        AT_CMD_PRE_DEFINE("+QMTCFG",           mqttBc26CFG,            attrQMTCFG,        AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC),
        AT_CMD_PRE_DEFINE("+QMTOPEN",          mqttBc26OPEN,           attrQMTOPEN,       AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC),
        AT_CMD_PRE_DEFINE("+QMTCLOSE",         mqttBc26CLOSE,          attrQMTCLOSE,      AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC),
        AT_CMD_PRE_DEFINE("+QMTCONN",          mqttBc26CONN,           attrQMTCONN,       AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC),
        AT_CMD_PRE_DEFINE("+QMTDISC",          mqttBc26DISC,           attrQMTDISC,       AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC),
        AT_CMD_PRE_DEFINE("+QMTSUB",           mqttBc26SUB,            attrQMTSUB,        AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC),
        AT_CMD_PRE_DEFINE("+QMTUNS",           mqttBc26UNS,            attrQMTUNS,        AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC),
        
// ******************************  MeiG KT add for BC260Y 2022.10.08  start ******************************
#if defined(FEATURE_BC260Y_AT_ENABLE)
		AT_CMD_PRE_DEFINE("+QMTPUB",           mqttBc26PUB,            attrQMTPUB,        AT_EXT_PARAM_CMD,   (12*AT_DEFAULT_TIMEOUT_SEC)),
#else
        AT_CMD_PRE_DEFINE("+QMTPUB",           mqttBc26PUB,            attrQMTPUB,        AT_EXT_PARAM_CMD,   (4*AT_DEFAULT_TIMEOUT_SEC)),
#endif
// ******************************  MeiG KT add for BC260Y 2022.10.08  end ******************************
        
#endif

#ifdef FEATURE_WAKAAMA_ENABLE
    // lwm2m---wakaama
	AT_CMD_PRE_DEFINE("+QLACFG",			lwm2mQCFG,			 attrQLACFG,			 AT_EXT_PARAM_CMD,	 AT_DEFAULT_TIMEOUT_SEC*13),  
    AT_CMD_PRE_DEFINE("+QLAREG",            lwm2mQLAREG,         NULL,                   AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC*13),
	AT_CMD_PRE_DEFINE("+QLADEREG",          lwm2mQLADELETE,      NULL,                   AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC*13),

    AT_CMD_PRE_DEFINE("+QLAOBSRSP",         lwm2mQLAOBSRRSP,     attrQLAOBSRRSP,           AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC),
    AT_CMD_PRE_DEFINE("+QLANOTIFY",         lwm2mQLANOTIFY,      attrQLANOTIFY,        AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC*2),
    AT_CMD_PRE_DEFINE("+QLADELOBJ",         lwm2mQLADELOBJ,      attrQLADELOBJ,          AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC*13),
    AT_CMD_PRE_DEFINE("+QLARDRSP",          lwm2mQLARDRSP,       attrQLARDRSP,           AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC),
    AT_CMD_PRE_DEFINE("+QLAWRRSP",          lwm2mQLAWRRSP,       attrQLAWRRSP,           AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC),
    AT_CMD_PRE_DEFINE("+QLAEXERSP",         lwm2mQLAEXERSP,      attrQLAEXERSP,          AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC),    

  #ifdef FEATURE_BC260Y_AT_ENABLE
	 AT_CMD_PRE_DEFINE("+QLACONFIG",		BC260Y_lwm2mQCONFIG,		  attrCONFIG,			  AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC*13),
	 AT_CMD_PRE_DEFINE("+QLAUPDATE",		BC260Y_lwm2mQLAUPDATE,	      attrQLAUPDATE,	      AT_EXT_PARAM_CMD,	 AT_DEFAULT_TIMEOUT_SEC*13),
	 AT_CMD_PRE_DEFINE("+QLAADDOBJ",		BC260Y_lwm2mQLAADDOBJ,	      attrQLAADDOBJ,		  AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC*13),
	 AT_CMD_PRE_DEFINE("+QLASTATUS",		BC260Y_lwm2mQLASTATUS,	      NULL,			          AT_EXT_PARAM_CMD,	 AT_DEFAULT_TIMEOUT_SEC),	

  #else
	 AT_CMD_PRE_DEFINE("+QLACONFIG",		 lwm2mQCONFIG,		  attrCONFIG,			  AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC*13),
     AT_CMD_PRE_DEFINE("+QLAUPDATE",         lwm2mQLAUPDATE,      attrQLAUPDATE,          AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC*13),
     AT_CMD_PRE_DEFINE("+QLAADDOBJ",         lwm2mQLAADDOBJ,      attrQLAADDOBJ,          AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC*13),
     AT_CMD_PRE_DEFINE("+QLASTATUS",         lwm2mQLASTATUS,      NULL,                   AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC),   

  #endif

#endif

	AT_CMD_PRE_DEFINE("+QGACT", 			nmQGACT,			   attrQGACT,		   AT_EXT_PARAM_CMD,	AT_DEFAULT_TIMEOUT_SEC), 
	AT_CMD_PRE_DEFINE("+QCGDEFCONT",		nmQCGDEFCONT,		   atttCGDEFCONT,		   AT_EXT_PARAM_CMD,	AT_DEFAULT_TIMEOUT_SEC), 
	AT_CMD_PRE_DEFINE("+QBANDSL",			nmQBANDSL,			   NULL,		  AT_EXT_PARAM_CMD,    AT_DEFAULT_TIMEOUT_SEC), 
	AT_CMD_PRE_DEFINE("+QLOCKF",			nmQLOCKF,			   attrQLOCKF,			AT_EXT_PARAM_CMD,	 AT_DEFAULT_TIMEOUT_SEC), 
	AT_CMD_PRE_DEFINE("+QCSEARFCN", 		nmQCSEARFCN,		   NULL,		  AT_EXT_PARAM_CMD,    AT_DEFAULT_TIMEOUT_SEC), 
	AT_CMD_PRE_DEFINE("+CPLS",				nmCPLS, 			   NULL,		  AT_EXT_PARAM_CMD,    AT_DEFAULT_TIMEOUT_SEC), 
	AT_CMD_PRE_DEFINE("+CPOL",				nmCPOL, 			   NULL,		  AT_EXT_PARAM_CMD,    AT_DEFAULT_TIMEOUT_SEC), 
	
	AT_CMD_PRE_DEFINE("+QICFG",				nmQICFG, 			   attrQICFG,		  AT_EXT_PARAM_CMD,    AT_DEFAULT_TIMEOUT_SEC), 

	

	AT_CMD_PRE_DEFINE("+QIOPEN",			nmQIOPEN,			   attrQIOPEN,			AT_EXT_PARAM_CMD,	 (8*AT_DEFAULT_TIMEOUT_SEC)), 
	AT_CMD_PRE_DEFINE("+QICLOSE",			nmQICLOSE,				attrQICLOSE,		  AT_EXT_PARAM_CMD,    AT_DEFAULT_TIMEOUT_SEC), 
	AT_CMD_PRE_DEFINE("+QISTATE",			nmQISTATE,				attrQISTATE,		  AT_EXT_PARAM_CMD,    AT_DEFAULT_TIMEOUT_SEC), 
	AT_CMD_PRE_DEFINE("+QISEND",			nmQISEND,			   attrQISEND,			AT_EXT_PARAM_CMD,	 AT_DEFAULT_TIMEOUT_SEC*12),			
	AT_CMD_PRE_DEFINE("+QISENDEX",			nmQISENDEX, 			 attrQISENDEX,			AT_EXT_PARAM_CMD,	 AT_DEFAULT_TIMEOUT_SEC), 

	AT_CMD_PRE_DEFINE("+QIDNSGIP",			nmQIDNSGIP, 			 attrQIDNSGIP,			AT_EXT_PARAM_CMD,	 AT_DEFAULT_TIMEOUT_SEC),			
	AT_CMD_PRE_DEFINE("+QIDNSCFG",			nmQIDNSCFG, 			 attrQIDNSCFG,			AT_EXT_PARAM_CMD,	 AT_DEFAULT_TIMEOUT_SEC),	
	AT_CMD_PRE_DEFINE("+QNTP",				nmQNTP, 			 attrQNTP,			AT_EXT_PARAM_CMD,	 AT_DEFAULT_TIMEOUT_SEC),
	AT_CMD_PRE_DEFINE("+QIRD",				nmQIRD, 			 attrQIRD,			AT_EXT_PARAM_CMD,	 AT_DEFAULT_TIMEOUT_SEC),		
	AT_CMD_PRE_DEFINE("+QIGETERROR",		nmQIGETERROR,			 NULL,			AT_EXT_ACT_CMD,  AT_DEFAULT_TIMEOUT_SEC),		
	AT_CMD_PRE_DEFINE("+QISWTMD",			nmQISWTMD,			 attrQISWTMD,			AT_EXT_PARAM_CMD,	 AT_DEFAULT_TIMEOUT_SEC),

	
#ifdef FEATURE_CTWINGV1_5_ENABLE
    // lwm2m---China Telecom---ctl
    AT_CMD_PRE_DEFINE("+QLWSERV",        ctm2mQLWSERV,         attrQLWSERV,         AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC),
    AT_CMD_PRE_DEFINE("+QLWCONF",        ctm2mQLWCONF,         attrQLWCONF,         AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC),
    AT_CMD_PRE_DEFINE("+QLWADDOBJ",      ctm2mQLWADDOBJ,       attrQLWADDOBJ,       AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC),
    AT_CMD_PRE_DEFINE("+QLWOPEN",        ctm2mQLWOPEN,         attrQLWOPEN,         AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC),    
    AT_CMD_PRE_DEFINE("+QLWUPDATE",      ctm2mQLWUPDATE,       attrQLWUPDATE   ,     AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC*8),//40s
    AT_CMD_PRE_DEFINE("+QLWCLOSE",       ctm2mQLWCLOSE,         NULL,               AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC*8),//40s
    AT_CMD_PRE_DEFINE("+QLWDATASEND",    ctm2mQLWDATASEND,     attrQLWDATASEND,      AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC*25),//125s
    AT_CMD_PRE_DEFINE("+QLWDATASTATUS",       ctm2mQLWDATASTATUS,         NULL,               AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC*8),//40s
    AT_CMD_PRE_DEFINE("+QLWRD",         ctm2mQLWRD,          attrQLWRD,               AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC),
    AT_CMD_PRE_DEFINE("+QLWCFG",         ctm2mQLWCFG,          attrQLWCFG,               AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC),
    AT_CMD_PRE_DEFINE("+QLWDEL",         ctm2mQLWDEL,          NULL,               AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC),


#endif

#ifdef FEATURE_BC260Y_AT_ENABLE
	AT_CMD_PRE_DEFINE("+NCFG",		 ctm2mQNCFG,		   attrNCFG, 		AT_EXT_PARAM_CMD,	AT_DEFAULT_TIMEOUT_SEC),	
	AT_CMD_PRE_DEFINE("+NCDPOPEN",		 ctm2mNCDPOPEN,		   attrNCDPOPEN, 		AT_EXT_PARAM_CMD,	AT_DEFAULT_TIMEOUT_SEC),
	AT_CMD_PRE_DEFINE("+NMGS",		 ctm2mNMGS, 	   attrNMGS,		AT_EXT_PARAM_CMD,	AT_DEFAULT_TIMEOUT_SEC),
	AT_CMD_PRE_DEFINE("+NCDPCLOSE",	ctm2mNCDPCLOSE, 	   NULL,		AT_EXT_PARAM_CMD,	AT_DEFAULT_TIMEOUT_SEC),
    AT_CMD_PRE_DEFINE("+NQMGR",             ctm2mNQMGR,          NULL   ,           AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC),
    AT_CMD_PRE_DEFINE("+QLWULDATASTATUS",   ctm2mQLWULDATASTATUS,NULL,              AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC),
    AT_CMD_PRE_DEFINE("+NMSTATUS",          ctm2mNMSTATUS,       NULL,              AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC),
    AT_CMD_PRE_DEFINE("+NNMI",              ctm2mNNMI,          attrNNMI,           AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC),
    AT_CMD_PRE_DEFINE("+QATWAKEUP",        psQATWAKEUP,          attrQATWAKEUP,          AT_EXT_PARAM_CMD,    AT_DEFAULT_TIMEOUT_SEC),   
    AT_CMD_PRE_DEFINE("+QNBIOTEVENT",        psQNBIOTEVENT,          attrQNBIOTEVENT,          AT_EXT_PARAM_CMD,    AT_DEFAULT_TIMEOUT_SEC),         	
    AT_CMD_PRE_DEFINE("+NMGR",              ctm2mNMGR,           NULL,              AT_EXT_PARAM_CMD,   AT_DEFAULT_TIMEOUT_SEC),
	//kt add
	AT_CMD_PRE_DEFINE("+MGNCFG",		 ctm2mMGQNCFG,		   attrNCFG,		AT_EXT_PARAM_CMD,	AT_DEFAULT_TIMEOUT_SEC),

#endif
	AT_CMD_PRE_DEFINE("+MGSLEEP",           atMGSLEEP,           attrMGSLEEP,         AT_EXT_PARAM_CMD,  AT_DEFAULT_TIMEOUT_SEC),

};



AtCmdPreDefInfoC *atcGetBc26AtCmdSeqPointer(void)
{
    return  (AtCmdPreDefInfoC *)bc26AtCmdTable;
}

UINT32 atcGetBc26AtCmdSeqNumb(void)
{
    return AT_NUM_OF_ARRAY(bc26AtCmdTable);
}




