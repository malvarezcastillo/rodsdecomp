local local1 = 0
if GetChrType(1) ~= -1 and GetJob(1) == 7 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 0) == false or GetChrType(2) ~= -1 and GetJob(2) == 7 and GetTrustLv(2) >= 3 and IsBestOfFreind(2, 0) == false then
  local1 = true
else
  local1 = false
end
local local2 = {}
LoadMesData("s0076d.msg")
local2.CLIANT = SearchUnitID(20, 84)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("ガイ ", "Guy　", "Guy　", local2.CLIANT)
if GetQuestID() ~= -1 and GetQuestID() ~= 76 then
  SetMes(5)
  WaitTime(0.5)
elseif CheckGameFlag(1581) == true and IsAllNoClassChangeCheck() == false then
  SetMes(6)
  WaitTime(0.5)
  OffGameFlag(1581)
  OnGameFlag(1583)
  OffGameFlag(1584)
  SetQuestID(-1)
  SetQuestTown(-1)
elseif CheckGameFlag(1581) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1581)
    OnGameFlag(1583)
    SetQuestID(-1)
    OffGameFlag(1584)
    SetQuestTown(-1)
    AllClearNoClassChange()
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(1581)
    SetQuestID(76)
    SetQuestTown(5)
  end
elseif local1 == true then
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(1583) == false then
      SetMes(4)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
    end
    SetQuestID(76)
    SetQuestTown(5)
    OnGameFlag(1581)
    if GetChrType(1) ~= -1 and GetJob(1) == 7 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 0) == false then
      SetNoClassChange(1, true)
    else
      SetNoClassChange(2, true)
    end
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1581)
    SetQuestID(-1)
    SetQuestTown(-1)
    AllClearNoClassChange()
  end
else
  SetMes(7)
  WaitTime(0.5)
end
ClearTalkInfo()
UnloadMesData()
