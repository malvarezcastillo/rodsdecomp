local local1 = false
if GetChrType(1) ~= -1 and GetJob(1) == 10 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 1) == false or GetChrType(2) ~= -1 and GetJob(2) == 10 and GetTrustLv(2) >= 3 and IsBestOfFreind(2, 1) == false then
  local1 = true
end
local local2 = {}
LoadMesData("s0085d.msg")
local2.CLIANT = SearchUnitID(20, 8)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("ジャズ ", "Jazz　", "Jazz　", local2.CLIANT)
if GetQuestID() ~= -1 and GetQuestID() ~= 85 then
  SetMes(37)
  WaitTime(0.5)
elseif CheckGameFlag(1781) == true and IsAllNoClassChangeCheck() == false then
  SetMes(38)
  WaitTime(0.5)
  OffGameFlag(1781)
  OnGameFlag(1783)
  OffGameFlag(1785)
  SetQuestID(-1)
  SetQuestTown(-1)
elseif CheckGameFlag(1781) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    SetMes(3)
    WaitTime(0.5)
    OffGameFlag(1781)
    OnGameFlag(1783)
    SetQuestID(-1)
    OffGameFlag(1785)
    SetQuestTown(-1)
    AllClearNoClassChange()
  else
    SetMes(4)
    WaitTime(0.5)
    OnGameFlag(1781)
    SetQuestID(85)
    SetQuestTown(5)
  end
elseif local1 == true then
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(1783) == false then
      SetMes(4)
      WaitTime(0.5)
      SetMes(5)
      WaitTime(0.5)
      SetMes(6)
      WaitTime(0.5)
      SetMes(7)
      WaitTime(0.5)
    else
      SetMes(4)
      WaitTime(0.5)
      SetMes(5)
      WaitTime(0.5)
      SetMes(6)
      WaitTime(0.5)
      SetMes(7)
      WaitTime(0.5)
    end
    SetQuestID(85)
    SetQuestTown(5)
    OnGameFlag(1781)
    if GetChrType(1) ~= -1 and GetJob(1) == 10 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 1) == false then
      SetNoClassChange(1, true)
    else
      SetNoClassChange(2, true)
    end
  else
    SetMes(2)
    WaitTime(0.5)
    SetMes(3)
    WaitTime(0.5)
    OffGameFlag(1781)
    SetQuestID(-1)
    SetQuestTown(-1)
    AllClearNoClassChange()
  end
else
  SetMes(36)
  WaitTime(0.5)
end
ClearTalkInfo()
UnloadMesData()
