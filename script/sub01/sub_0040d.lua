local local1 = {}
LoadMesData("s0040d.msg")
local1.CLIANT = SearchUnitID(20, 80)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("クリフ ", "Cliff　", "Cliff　", local1.CLIANT)
if GetQuestID() == 40 and CheckGameFlag(791) == true and (20 > GetJobLevel(0) and GetJob(0) == 1 or GetJob(0) ~= 8 and GetJob(0) ~= 1) then
  SetMes(6)
  WaitTime(0.5)
  OffGameFlag(791)
  OnGameFlag(793)
  SetQuestID(-1)
  SetQuestTown(-1)
elseif GetQuestID() ~= -1 and GetQuestID() ~= 40 then
  SetMes(5)
  WaitTime(0.5)
elseif CheckGameFlag(791) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(791)
    OnGameFlag(793)
    SetQuestID(-1)
    SetQuestTown(-1)
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(791)
    SetQuestID(40)
    SetQuestTown(5)
  end
else
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(793) == false then
      SetMes(4)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
    end
    SetQuestID(40)
    SetQuestTown(5)
    OnGameFlag(791)
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(791)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
end
ClearTalkInfo()
UnloadMesData()
