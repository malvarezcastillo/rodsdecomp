local local1 = {}
LoadMesData("s0043d.msg")
local1.CLIANT = SearchUnitID(20, 82)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("ジーダ ", "Zeeter　", "Zeeter　", local1.CLIANT)
if GetQuestID() == 43 and CheckGameFlag(815) == true and 20 > GetJobLevel(0) and GetJob(0) ~= 3 and GetJob(0) ~= 10 then
  SetMes(20)
  WaitTime(0.5)
  OffGameFlag(815)
  OnGameFlag(817)
  SetQuestID(-1)
  SetQuestTown(-1)
elseif GetQuestID() ~= -1 and GetQuestID() ~= 43 then
  SetMes(19)
  WaitTime(0.5)
elseif CheckGameFlag(815) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(815)
    OnGameFlag(817)
    SetQuestID(-1)
    SetQuestTown(-1)
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(815)
    SetQuestID(43)
    SetQuestTown(5)
  end
else
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(817) == false then
      SetMes(4)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
    end
    SetQuestID(43)
    SetQuestTown(5)
    OnGameFlag(815)
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(815)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
end
ClearTalkInfo()
UnloadMesData()
