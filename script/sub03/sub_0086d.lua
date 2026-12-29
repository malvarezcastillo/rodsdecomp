local local1 = false
if GetChrType(1) ~= -1 and GetJob(1) == 13 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 1) == false or GetChrType(2) ~= -1 and GetJob(2) == 13 and GetTrustLv(2) >= 3 and IsBestOfFreind(2, 1) == false then
  local1 = true
end
local local2 = {}
LoadMesData("s0086d.msg")
local2.CLIANT = SearchUnitID(20, 85)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("ブーゲル ", "Bughill　", "Bughill　", local2.CLIANT)
if GetQuestID() ~= -1 and GetQuestID() ~= 86 then
  SetMes(31)
  WaitTime(0.5)
elseif CheckGameFlag(1811) == true and IsAllNoClassChangeCheck() == false then
  SetMes(29)
  WaitTime(0.5)
  OffGameFlag(1811)
  OnGameFlag(1813)
  OffGameFlag(1815)
  SetQuestID(-1)
  if GetItemNum(22, 21) >= 1 then
    SubItem(22, 21, 1)
  end
  OffGameFlag(1814)
  SetQuestTown(-1)
elseif CheckGameFlag(1811) == true then
  SetBranch(0)
  SetMes(30)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(4)
    WaitTime(0.5)
    SetMes(5)
    WaitTime(0.5)
    SetMes(6)
    WaitTime(0.5)
    SetMes(7)
    WaitTime(0.5)
    OffGameFlag(1811)
    OnGameFlag(1813)
    SetQuestID(-1)
    OffGameFlag(1815)
    if GetItemNum(22, 21) >= 1 then
      SubItem(22, 21, 1)
    end
    OffGameFlag(1814)
    SetQuestTown(-1)
    AllClearNoClassChange()
  else
    SetMes(8)
    WaitTime(0.5)
    SetMes(9)
    WaitTime(0.5)
    SetMes(10)
    WaitTime(0.5)
    OnGameFlag(1811)
    SetQuestID(86)
    SetQuestTown(5)
  end
elseif local1 == true then
  SetMes(0)
  WaitTime(0.5)
  SetBranch(0)
  SetMes(2)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(1813) == false then
      SetMes(8)
      WaitTime(0.5)
      SetMes(9)
      WaitTime(0.5)
      SetMes(10)
      WaitTime(0.5)
    else
      SetMes(8)
      WaitTime(0.5)
      SetMes(9)
      WaitTime(0.5)
      SetMes(10)
      WaitTime(0.5)
    end
    SetQuestID(86)
    SetQuestTown(5)
    OnGameFlag(1811)
    if GetChrType(1) ~= -1 and GetJob(1) == 13 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 1) == false then
      SetNoClassChange(1, true)
    else
      SetNoClassChange(2, true)
    end
  else
    SetMes(4)
    WaitTime(0.5)
    SetMes(5)
    WaitTime(0.5)
    SetMes(6)
    WaitTime(0.5)
    SetMes(7)
    WaitTime(0.5)
    OffGameFlag(1811)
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
