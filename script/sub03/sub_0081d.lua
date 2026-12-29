local local1 = false
if GetChrType(1) ~= -1 and GetJob(1) == 8 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 1) == false and GetChrType(1) ~= 2 or GetChrType(2) ~= -1 and GetJob(2) == 8 and GetTrustLv(2) >= 3 and IsBestOfFreind(2, 1) == false and GetChrType(2) ~= 2 then
  local1 = true
end
local local2 = {}
LoadMesData("s0081d.msg")
local2.CLIFF = SearchUnitID(20, 28)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("ジン ", "Gin　", "Gin　", local2.CLIFF)
if GetQuestID() ~= -1 and GetQuestID() ~= 81 then
  SetMes(5)
  WaitTime(0.5)
elseif CheckGameFlag(1706) == true and IsAllNoClassChangeCheck() == false then
  SetMes(6)
  WaitTime(0.5)
  OffGameFlag(1706)
  OnGameFlag(1708)
  OffGameFlag(1709)
  SetQuestID(-1)
  SetQuestTown(-1)
elseif CheckGameFlag(1706) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1706)
    OnGameFlag(1708)
    SetQuestID(-1)
    OffGameFlag(1709)
    SetQuestTown(-1)
    AllClearNoClassChange()
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(1706)
    SetQuestID(81)
    SetQuestTown(5)
  end
elseif local1 == true then
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(1708) == false then
      SetMes(4)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
    end
    SetQuestID(81)
    SetQuestTown(5)
    OnGameFlag(1706)
    if GetChrType(1) ~= -1 and GetJob(1) == 8 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 1) == false and GetChrType(1) ~= 2 then
      SetNoClassChange(1, true)
    else
      SetNoClassChange(2, true)
    end
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1706)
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
