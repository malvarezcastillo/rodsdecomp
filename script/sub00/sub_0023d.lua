local local1 = {}
LoadMesData("s0023d.msg")
local1.CLIANT = SearchUnitID(20, 87)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("ジロー ", "Jiro　", "Jiro　", local1.CLIANT)
if GetQuestID() == 23 and CheckGameFlag(610) == true and (GetJobLevel(0) < 40 and GetJob(0) == 3 or GetJob(0) ~= 3 and GetJob(0) ~= 10) then
  SetMes(7)
  WaitTime(0.5)
  OffGameFlag(610)
  OffGameFlag(613)
  OnGameFlag(612)
  SetQuestID(-1)
  SetQuestTown(-1)
elseif GetQuestID() ~= -1 and GetQuestID() ~= 23 then
  SetMes(6)
  WaitTime(0.5)
elseif CheckGameFlag(610) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(610)
    OffGameFlag(613)
    OnGameFlag(612)
    SetQuestID(-1)
    SetQuestTown(-1)
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(610)
    SetQuestID(23)
    SetQuestTown(5)
  end
else
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(612) == false then
      SetMes(4)
      WaitTime(0.5)
      SetMes(5)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
    end
    SetQuestID(23)
    SetQuestTown(5)
    OnGameFlag(610)
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(610)
    OffGameFlag(613)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
end
ClearTalkInfo()
UnloadMesData()
