local local1 = 0
if GetChrType(1) ~= -1 and GetJob(1) == 5 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 0) == false and GetChrType(1) ~= 3 or GetChrType(2) ~= -1 and GetJob(2) == 5 and GetTrustLv(2) >= 3 and IsBestOfFreind(2, 0) == false and GetChrType(2) ~= 3 then
  local1 = true
else
  local1 = false
end
local local2 = {}
LoadMesData("s0072d.msg")
local2.CLIANT = SearchUnitID(20, 84)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("ギルド職員 ", "Guild Worker 　", "Guild Worker 　", local2.CLIANT)
if GetQuestID() ~= -1 and GetQuestID() ~= 72 then
  SetMes(5)
  WaitTime(0.5)
elseif CheckGameFlag(1509) == true and IsAllNoClassChangeCheck() == false then
  SetMes(6)
  WaitTime(0.5)
  OffGameFlag(1509)
  OnGameFlag(1511)
  OffGameFlag(1512)
  OffGameFlag(1513)
  OffGameFlag(1514)
  SetQuestID(-1)
  SetQuestTown(-1)
elseif CheckGameFlag(1509) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1509)
    OnGameFlag(1511)
    SetQuestID(-1)
    OffGameFlag(1512)
    OffGameFlag(1513)
    OffGameFlag(1514)
    SetQuestTown(-1)
    AllClearNoClassChange()
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(1509)
    SetQuestID(72)
    SetQuestTown(5)
  end
elseif local1 == true then
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(1511) == false then
      SetMes(4)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
    end
    SetQuestID(72)
    SetQuestTown(5)
    OnGameFlag(1509)
    if GetChrType(1) ~= -1 and GetJob(1) == 5 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 0) == false and GetChrType(1) ~= 3 then
      SetNoClassChange(1, true)
    else
      SetNoClassChange(2, true)
    end
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1509)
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
