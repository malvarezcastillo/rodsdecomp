local local1 = {}
LoadMesData("s0042d.msg")
local1.CLIANT = SearchUnitID(20, 83)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("リックス ", "Rick　", "Rick　", local1.CLIANT)
if GetQuestID() == 42 and CheckGameFlag(808) == true and 20 > GetJobLevel(0) and GetJob(0) ~= 5 and GetJob(0) ~= 12 then
  SetMes(10)
  WaitTime(0.5)
  OffGameFlag(808)
  OnGameFlag(810)
  SetQuestID(-1)
  if GetItemNum(22, 17) >= 1 then
    SubItem(22, 17, 1)
  end
  OffGameFlag(811)
  SetQuestTown(-1)
elseif GetQuestID() ~= -1 and GetQuestID() ~= 42 then
  SetMes(9)
  WaitTime(0.5)
elseif CheckGameFlag(808) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(808)
    OnGameFlag(810)
    SetQuestID(-1)
    if GetItemNum(22, 17) >= 1 then
      SubItem(22, 17, 1)
    end
    OffGameFlag(811)
    SetQuestTown(-1)
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(808)
    SetQuestID(42)
    SetQuestTown(5)
  end
else
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(810) == false then
      SetMes(3)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
    end
    SetQuestID(42)
    SetQuestTown(5)
    OnGameFlag(808)
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(808)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
end
ClearTalkInfo()
UnloadMesData()
