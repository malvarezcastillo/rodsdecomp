local local1 = false
if GetChrType(1) ~= -1 and GetJob(1) == 11 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 1) == false or GetChrType(2) ~= -1 and GetJob(2) == 11 and GetTrustLv(2) >= 3 and IsBestOfFreind(2, 1) == false then
  local1 = true
end
local local2 = {}
LoadMesData("s0084d.msg")
local2.CLIANT = SearchUnitID(20, 3)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("ジェニー ", "Jenny　", "Jenny　", local2.CLIANT)
if GetQuestID() ~= -1 and GetQuestID() ~= 84 then
  SetMes(5)
  WaitTime(0.5)
elseif CheckGameFlag(1752) == true and IsAllNoClassChangeCheck() == false then
  SetMes(6)
  WaitTime(0.5)
  OffGameFlag(1752)
  OnGameFlag(1754)
  OffGameFlag(1756)
  SetQuestID(-1)
  SetQuestTown(-1)
elseif CheckGameFlag(1752) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1752)
    OnGameFlag(1754)
    SetQuestID(-1)
    OffGameFlag(1756)
    SetQuestTown(-1)
    AllClearNoClassChange()
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(1752)
    SetQuestID(84)
    SetQuestTown(5)
  end
elseif local1 == true then
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(1754) == false then
      SetMes(4)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
    end
    SetQuestID(84)
    SetQuestTown(5)
    OnGameFlag(1752)
    if GetChrType(1) ~= -1 and GetJob(1) == 11 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 1) == false then
      SetNoClassChange(1, true)
    else
      SetNoClassChange(2, true)
    end
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1752)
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
