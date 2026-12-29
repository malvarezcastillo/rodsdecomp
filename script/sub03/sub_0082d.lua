local local1 = false
if GetChrType(1) ~= -1 and GetJob(1) == 9 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 1) == false and GetChrType(1) ~= 4 or GetChrType(2) ~= -1 and GetJob(2) == 9 and GetTrustLv(2) >= 3 and IsBestOfFreind(2, 1) == false and GetChrType(2) ~= 4 then
  local1 = true
end
local local2 = {}
LoadMesData("s0082d.msg")
local2.CLIANT = SearchUnitID(20, 85)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("マリー ", "Marie　", "Marie　", local2.CLIANT)
if GetQuestID() ~= -1 and GetQuestID() ~= 82 then
  SetMes(5)
  WaitTime(0.5)
elseif CheckGameFlag(1721) == true and IsAllNoClassChangeCheck() == false then
  SetMes(6)
  WaitTime(0.5)
  OffGameFlag(1721)
  OnGameFlag(1723)
  OffGameFlag(1724)
  SetQuestID(-1)
  SetQuestTown(-1)
elseif CheckGameFlag(1721) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1721)
    OnGameFlag(1723)
    SetQuestID(-1)
    OffGameFlag(1724)
    SetQuestTown(-1)
    AllClearNoClassChange()
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(1721)
    SetQuestID(82)
    SetQuestTown(5)
  end
elseif local1 == true then
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(1723) == false then
      SetMes(4)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
    end
    SetQuestID(82)
    SetQuestTown(5)
    OnGameFlag(1721)
    if GetChrType(1) ~= -1 and GetJob(1) == 9 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 1) == false and GetChrType(1) ~= 4 then
      SetNoClassChange(1, true)
    else
      SetNoClassChange(2, true)
    end
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1721)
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
