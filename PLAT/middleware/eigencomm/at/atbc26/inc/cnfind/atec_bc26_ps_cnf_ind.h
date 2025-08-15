/******************************************************************************

*(C) Copyright 2018 EIGENCOMM International Ltd.

* All Rights Reserved

******************************************************************************
*  Filename: atec_ref_ps_cnf_ind.h
*
*  Description:
*
*  History:
*
*  Notes:
*
******************************************************************************/
#ifndef __ATEC_BC26_PS_CNF_IND_H__
#define __ATEC_BC26_PS_CNF_IND_H__

#include "cmicomm.h"




void atBc26DevProcCmiCnf(CacCmiCnf *pCmiCnf);
void atBc26MmProcCmiCnf(CacCmiCnf *pCmiCnf);
void atBc26PsProcCmiCnf(CacCmiCnf *pCmiCnf);
void atBc26SimProcCmiCnf(CacCmiCnf *pCmiCnf);
void atRefSmsProcCmiCnf(CacCmiCnf * pCmiCnf);

void atRefDevProcCmiInd(CacCmiInd *pCmiInd);
void atRefMmProcCmiInd(CacCmiInd *pCmiInd);
void atRefPsProcCmiInd(CacCmiInd *pCmiInd);
void atRefSimProcCmiInd(CacCmiInd *pCmiInd);
void atRefSmsProcCmiInd(CacCmiInd *pCmiInd);


void atBc26RefProcApplCnf(CmsApplCnf *pCmsCnf);


CmsRetId mmQEDRXCFGGetCnf(UINT16 reqHandle, UINT16 rc, void *paras);
CmsRetId mmQEDRXCFGSetCnf(UINT16 reqHandle, UINT16 rc, void *paras);


#endif

