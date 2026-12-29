local local1 = {}
LoadMesData("s0024d.msg")
local1.CLIANT = SearchUnitID(20, 12)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("マルコ ", "Marco　", "Marco　", local1.CLIANT)
if GetQuestID() == 24 and CheckGameFlag(617) == true and (GetJobLevel(0) < 40 and GetJob(0) == 6 or GetJob(0) ~= 6 and GetJob(0) ~= 13) then
  SetMes(8)
  WaitTime(0.5)
  OffGameFlag(617)
  OnGameFlag(619)
  SetQuestID(-1)
  SetQuestTown(-1)
elseif GetQuestID() ~= -1 and GetQuestID() ~= 24 then
  SetMes(7)
  WaitTime(0.5)
elseif CheckGameFlag(617) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(617)
    OnGameFlag(619)
    SetQuestID(-1)
    SetQuestTown(-1)
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(617)
    SetQuestID(24)
    SetQuestTown(5)
  end
elseif CheckGameFlag(616) == true and (GetJobLevel(0) < 40 and GetJob(0) == 6 or GetJob(0) ~= 6 and GetJob(0) ~= 13) then
  SetMes(9)
  WaitTime(0.5)
else
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(619) == false then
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
    SetQuestID(24)
    SetQuestTown(5)
    OnGameFlag(617)
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(617)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
end
ClearTalkInfo()
UnloadMesData()
