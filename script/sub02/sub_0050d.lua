local local1 = {}
LoadMesData("s0050d.msg")
local1.CLIANT = SearchUnitID(20, 89)
RegistTalkInfoL("フォン老師", "Master Phuong　", "Master Phuong　", local1.CLIANT, 120)
if GetQuestID() == 50 and CheckGameFlag(966) == true and (20 > GetJobLevel(0) and GetJob(0) == 7 or GetJob(0) ~= 7 and GetJob(0) ~= 14) then
  SetMes(6)
  WaitTime(0.5)
  OffGameFlag(966)
  OnGameFlag(968)
  SetQuestID(-1)
  SetQuestTown(-1)
elseif GetQuestID() ~= -1 and GetQuestID() ~= 50 then
  SetMes(5)
  WaitTime(0.5)
elseif CheckGameFlag(966) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(966)
    OnGameFlag(968)
    SetQuestID(-1)
    SetQuestTown(-1)
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(966)
    SetQuestID(50)
    SetQuestTown(5)
  end
else
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(968) == false then
      SetMes(4)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
    end
    SetQuestID(50)
    SetQuestTown(5)
    OnGameFlag(966)
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(966)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
end
ClearTalkInfo()
UnloadMesData()
