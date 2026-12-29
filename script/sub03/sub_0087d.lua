local local1 = false
if GetChrType(1) ~= -1 and GetJob(1) == 14 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 1) == false or GetChrType(2) ~= -1 and GetJob(2) == 14 and GetTrustLv(2) >= 3 and IsBestOfFreind(2, 1) == false then
  local1 = true
end
local local2 = {}
LoadMesData("s0087d.msg")
local2.CLIANT = SearchUnitID(20, 42)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("リー師範 ", "Master Li　", "Master Li　", local2.CLIANT)
if GetQuestID() ~= -1 and GetQuestID() ~= 87 then
  SetMes(5)
  WaitTime(0.5)
elseif CheckGameFlag(1826) == true and IsAllNoClassChangeCheck() == false then
  SetMes(6)
  WaitTime(0.5)
  OffGameFlag(1826)
  OnGameFlag(1828)
  OffGameFlag(1830)
  SetQuestID(-1)
  SetQuestTown(-1)
elseif CheckGameFlag(1826) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1826)
    OnGameFlag(1828)
    SetQuestID(-1)
    OffGameFlag(1830)
    SetQuestTown(-1)
    AllClearNoClassChange()
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(1826)
    SetQuestID(87)
    SetQuestTown(5)
  end
elseif local1 == true then
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(1828) == false then
      SetMes(3)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
    end
    SetQuestID(87)
    SetQuestTown(5)
    OnGameFlag(1826)
    if GetChrType(1) ~= -1 and GetJob(1) == 14 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 1) == false then
      SetNoClassChange(1, true)
    else
      SetNoClassChange(2, true)
    end
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1826)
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
