local local1 = false
if GetChrType(1) ~= -1 and GetJob(1) == 15 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 1) == false and GetChrType(1) ~= 1 or GetChrType(2) ~= -1 and GetJob(2) == 15 and GetTrustLv(2) >= 3 and IsBestOfFreind(2, 1) == false and GetChrType(2) ~= 1 then
  local1 = true
end
local local2 = {}
LoadMesData("s0100d.msg")
local2.KEY_SHARMAN = SearchUnitID(20, 78)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("不思議な女性", "Mysterious Woman　", "Mysterious Woman　", local2.KEY_SHARMAN)
if GetQuestID() ~= -1 and GetQuestID() ~= 100 then
  SetMes(5)
  WaitTime(0.5)
elseif CheckGameFlag(1860) == true and IsAllNoClassChangeCheck() == false then
  SetMes(6)
  WaitTime(0.5)
  OffGameFlag(1860)
  OnGameFlag(1862)
  OffGameFlag(1863)
  SetQuestID(-1)
  SetQuestTown(-1)
elseif CheckGameFlag(1860) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1860)
    OnGameFlag(1862)
    SetQuestID(-1)
    OffGameFlag(1863)
    SetQuestTown(-1)
    AllClearNoClassChange()
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(1860)
    SetQuestID(100)
    SetQuestTown(5)
  end
elseif local1 == true then
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(1862) == false then
      SetMes(4)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
    end
    SetQuestID(100)
    SetQuestTown(5)
    OnGameFlag(1860)
    if GetChrType(1) ~= -1 and GetJob(1) == 15 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 1) == false and GetChrType(1) ~= 1 then
      SetNoClassChange(1, true)
    else
      SetNoClassChange(2, true)
    end
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1860)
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
