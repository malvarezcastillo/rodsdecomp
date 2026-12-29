local local1 = {}
local local2, local3, local4
LoadMesData("s0051d.msg")
local1.MASTER = SearchUnitID(20, 4)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("ガーベラ ", "Gabera　", "Gabera　", local1.MASTER)
if GetQuestID() ~= -1 and GetQuestID() ~= 51 then
  SetMes(10)
  WaitTime(0.5)
elseif SearchPartyMember(4) == false and CheckGameFlag(981) == true then
  SetBranch(0)
  SetMes(8)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(981)
    OnGameFlag(983)
    SetQuestID(-1)
    SetQuestTown(-1)
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(981)
  end
elseif CheckGameFlag(981) == true and GetQuestID() ~= -1 and GetQuestID() ~= 51 then
  SetMes(7)
  WaitTime(0.5)
elseif CheckGameFlag(981) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(981)
    OnGameFlag(983)
    SetQuestID(-1)
    SetQuestTown(-1)
  else
    SetMes(3)
    WaitTime(0.5)
    SetQuestID(51)
    SetQuestTown(5)
    OnGameFlag(981)
  end
elseif SearchPartyMember(4) == true then
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(983) == false then
      SetMes(4)
      WaitTime(0.5)
      SetMes(5)
      WaitTime(0.5)
      SetMes(6)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
    end
    SetQuestID(51)
    SetQuestTown(5)
    OnGameFlag(981)
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(981)
  end
else
  SetMes(11)
  WaitTime(0.5)
end
ClearTalkInfo()
UnloadMesData()
