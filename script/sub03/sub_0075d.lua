local local1 = false
if GetChrType(1) ~= -1 and GetJob(1) == 6 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 0) == false or GetChrType(2) ~= -1 and GetJob(2) == 6 and GetTrustLv(2) >= 3 and IsBestOfFreind(2, 0) == false then
  local1 = true
end
local local2 = {}
LoadMesData("s0075d.msg")
local2.CLIANT = SearchUnitID(20, 51)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("ビーゲル ", "Biger　", "Biger　", local2.CLIANT)
if GetQuestID() ~= -1 and GetQuestID() ~= 75 then
  SetMes(5)
  WaitTime(0.5)
elseif CheckGameFlag(1535) == true and IsAllNoClassChangeCheck() == false then
  SetMes(6)
  WaitTime(0.5)
  OffGameFlag(1535)
  OnGameFlag(1537)
  OffGameFlag(1538)
  OffGameFlag(1539)
  OffGameFlag(1540)
  SetQuestID(-1)
  SetQuestTown(-1)
elseif CheckGameFlag(1535) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1535)
    OnGameFlag(1537)
    SetQuestID(-1)
    SetQuestTown(-1)
    OffGameFlag(1538)
    OffGameFlag(1539)
    OffGameFlag(1540)
    AllClearNoClassChange()
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(1535)
    SetQuestID(75)
    SetQuestTown(5)
  end
else
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(1537) == false then
      SetMes(4)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
    end
    SetQuestID(75)
    SetQuestTown(5)
    OnGameFlag(1535)
    if GetChrType(1) ~= -1 and GetJob(1) == 6 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 0) == false then
      SetNoClassChange(1, true)
    else
      SetNoClassChange(2, true)
    end
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1535)
    SetQuestID(-1)
    SetQuestTown(-1)
    AllClearNoClassChange()
  end
end
ClearTalkInfo()
UnloadMesData()
