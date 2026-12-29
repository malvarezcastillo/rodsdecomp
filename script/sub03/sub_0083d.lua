local local1 = false
if GetChrType(1) ~= -1 and GetJob(1) == 12 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 1) == false and GetChrType(1) ~= 3 or GetChrType(2) ~= -1 and GetJob(2) == 12 and GetTrustLv(2) >= 3 and IsBestOfFreind(2, 1) == false and GetChrType(2) ~= 3 then
  local1 = true
end
local local2 = {}
LoadMesData("s0083d.msg")
local2.CLIANT = SearchUnitID(20, 10)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("ブリッツ ", "Fritz　", "Fritz　", local2.CLIANT)
if GetQuestID() ~= -1 and GetQuestID() ~= 83 then
  SetMes(5)
  WaitTime(0.5)
elseif CheckGameFlag(1741) == true and IsAllNoClassChangeCheck() == false then
  SetMes(6)
  WaitTime(0.5)
  OffGameFlag(1741)
  OnGameFlag(1743)
  OffGameFlag(1748)
  SetQuestID(-1)
  SetQuestTown(-1)
elseif CheckGameFlag(1741) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1741)
    OnGameFlag(1743)
    SetQuestID(-1)
    OffGameFlag(1748)
    SetQuestTown(-1)
    AllClearNoClassChange()
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(1741)
    SetQuestID(83)
    SetQuestTown(5)
  end
elseif local1 == true then
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(1743) == false then
      SetMes(4)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
    end
    SetQuestID(83)
    SetQuestTown(5)
    OnGameFlag(1741)
    if GetChrType(1) ~= -1 and GetJob(1) == 12 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 1) == false and GetChrType(1) ~= 3 then
      SetNoClassChange(1, true)
    else
      SetNoClassChange(2, true)
    end
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1741)
    SetQuestID(-1)
    SetQuestTown(-1)
    AllClearNoClassChange()
  end
else
  WaitTime(0.5)
end
ClearTalkInfo()
UnloadMesData()
