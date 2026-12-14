#ifndef _TASK_PARA_H_
#define _TASK_PARA_H_

#if(MD_CSG2015)
BYTE sys_CSGGetGTaskNum(void);
BYTE sys_CSGGetFwdTaskNum(void);
BOOL sys_CSGCfgGTask(BYTE byTaskNo,TCSGGTaskCfg *pCfg);
BOOL sys_CSGGetGTaskCfg(BYTE byTaskNo,TCSGGTaskCfg *pCfg);
BOOL sys_CSGCfgFwdTask(BYTE byTaskNo,TCSGFwdTaskCfg *pCfg);
BOOL sys_CSGGetFwdTaskCfg(BYTE byTaskNo,TCSGFwdTaskCfg *pCfg);
TCSGFwdTaskCfg *pGetCSGFwdTaskCfg(BYTE byNo);
BOOL sys_CSGGTask2No(BYTE byTaskNo,BYTE *pbyNo);
TCSGGTaskCfg *pGetCSGGTaskCfg(BYTE byNo);
BOOL sys_CSGNo2GTask(BYTE byNo,BYTE *pbyTaskNo);
BOOL sys_CSGFwdTask2No(BYTE byTaskNo,BYTE *pbyNo);
BOOL sys_CSGNo2FwdTask(BYTE byNo,BYTE *pbyTaskNo);
BOOL IsHaveLoadTask(void);
void ComTaskExeDaemon(void);
void SetTaskFlag(TCSGGTaskCfg *pCfg);
void SetCurvCJInterval(void);
#endif
#endif
