local local1 = false
if GetChrType(1) ~= -1 and GetJob(1) == 16 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 1) == false or GetChrType(2) ~= -1 and GetJob(2) == 16 and GetTrustLv(2) >= 3 and IsBestOfFreind(2, 1) == false then
  local1 = true
end
local local2 = {}
LoadMesData("s0099d.msg")
local2.MAGICIAN = SearchUnitID(20, 13)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("黒い魔法使い", "Dark Magician　", "Dark Magician　", local2.MAGICIAN)
if GetQuestID() ~= -1 and GetQuestID() ~= 99 then
  SetMes(17)
  WaitTime(0.5)
elseif CheckGameFlag(1852) == true and IsAllNoClassChangeCheck() == false then
  SetMes(18)
  WaitTime(0.5)
  OffGameFlag(1852)
  OnGameFlag(1854)
  OffGameFlag(1855)
  SetQuestID(-1)
  SetQuestTown(-1)
elseif CheckGameFlag(1852) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1852)
    OnGameFlag(1854)
    SetQuestID(-1)
    OffGameFlag(1855)
    SetQuestTown(-1)
    AllClearNoClassChange()
  else
    SetMes(3)
    WaitTime(0.5)
    SetMes(4)
    WaitTime(0.5)
    SetMes(5)
    WaitTime(0.5)
    SetMes(6)
    WaitTime(0.5)
    OnGameFlag(1852)
    SetQuestID(99)
    SetQuestTown(5)
  end
elseif local1 == true then
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(1854) == false then
      SetMes(7)
      WaitTime(0.5)
      SetMes(8)
      WaitTime(0.5)
      SetMes(9)
      WaitTime(0.5)
      SetMes(10)
      WaitTime(0.5)
      SetMes(11)
      WaitTime(0.5)
      SetMes(12)
      WaitTime(0.5)
      SetMes(13)
      WaitTime(0.5)
      SetMes(14)
      WaitTime(0.5)
      SetMes(15)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
      SetMes(4)
      WaitTime(0.5)
      SetMes(5)
      WaitTime(0.5)
      SetMes(6)
      WaitTime(0.5)
    end
    SetQuestID(99)
    SetQuestTown(5)
    OnGameFlag(1852)
    if GetChrType(1) ~= -1 and GetJob(1) == 16 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 1) == false then
      SetNoClassChange(1, true)
    else
      SetNoClassChange(2, true)
    end
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1852)
    SetQuestID(-1)
    SetQuestTown(-1)
    AllClearNoClassChange()
  end
else
  SetMes(17)
  WaitTime(0.5)
end
ClearTalkInfo()
UnloadMesData()
