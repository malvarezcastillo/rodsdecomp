local local1 = {}
LoadMesData("s0022d.msg")
local1.CLIANT = SearchUnitID(20, 32)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("セツナ ", "Setsuna　", "Setsuna　", local1.CLIANT)
if GetQuestID() == 22 and CheckGameFlag(603) == true and (GetJobLevel(0) < 40 and GetJob(0) == 5 or GetJob(0) ~= 5 and GetJob(0) ~= 12) then
  SetMes(6)
  WaitTime(0.5)
  OffGameFlag(603)
  OnGameFlag(605)
  SetQuestID(-1)
  if GetItemNum(22, 13) >= 1 then
    SubItem(22, 13, 1)
  end
  OffGameFlag(606)
  SetQuestTown(-1)
elseif GetQuestID() ~= -1 and GetQuestID() ~= 22 then
  SetMes(5)
  WaitTime(0.5)
elseif CheckGameFlag(603) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(603)
    OnGameFlag(605)
    SetQuestID(-1)
    if GetItemNum(22, 13) >= 1 then
      SubItem(22, 13, 1)
    end
    OffGameFlag(606)
    SetQuestTown(-1)
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(603)
    SetQuestID(22)
    SetQuestTown(5)
  end
else
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(605) == false then
      SetMes(4)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
    end
    SetQuestID(22)
    SetQuestTown(5)
    OnGameFlag(603)
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(603)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
end
ClearTalkInfo()
UnloadMesData()
