local local1 = 0
if GetChrType(1) ~= -1 and GetJob(1) == 4 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 0) == false or GetChrType(2) ~= -1 and GetJob(2) == 4 and GetTrustLv(2) >= 3 and IsBestOfFreind(2, 0) == false then
  local1 = true
else
  local1 = false
end
local local2 = {}
LoadMesData("s0073d.msg")
local2.CLIANT = SearchUnitID(20, 86)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("ギルド職員 ", "Guild Worker 　", "Guild Worker 　", local2.CLIANT)
if GetQuestID() ~= -1 and GetQuestID() ~= 73 then
  SetMes(5)
  WaitTime(0.5)
elseif CheckGameFlag(1519) == true and IsAllNoClassChangeCheck() == false then
  SetMes(6)
  WaitTime(0.5)
  OffGameFlag(1519)
  OnGameFlag(1521)
  OffGameFlag(1522)
  SetQuestID(-1)
  SetQuestTown(-1)
elseif CheckGameFlag(1519) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1519)
    OnGameFlag(1521)
    SetQuestID(-1)
    OffGameFlag(1522)
    SetQuestTown(-1)
    AllClearNoClassChange()
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(1519)
    SetQuestID(73)
    SetQuestTown(5)
  end
elseif local1 == true then
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(1521) == false then
      SetMes(4)
      WaitTime(0.5)
      SetMes(7)
      WaitTime(0.5)
      SetMes(9)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
    end
    SetQuestID(73)
    SetQuestTown(5)
    OnGameFlag(1519)
    if GetChrType(1) ~= -1 and GetJob(1) == 4 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 0) == false then
      SetNoClassChange(1, true)
    else
      SetNoClassChange(2, true)
    end
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1519)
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
