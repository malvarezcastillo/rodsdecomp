local local1 = {}
LoadMesData("s0048d.msg")
local1.CLIANT = SearchUnitID(20, 79)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("バーゲル ", "Barghill　", "Barghill　", local1.CLIANT)
if GetQuestID() == 48 and CheckGameFlag(914) == true and 20 > GetJobLevel(0) and GetJob(0) ~= 6 and GetJob(0) ~= 13 then
  SetMes(6)
  WaitTime(0.5)
  OffGameFlag(914)
  OnGameFlag(916)
  SetQuestID(-1)
  SetQuestTown(-1)
elseif GetQuestID() ~= -1 and GetQuestID() ~= 48 and GetJob(0) ~= 6 and GetJob(0) ~= 13 then
  SetMes(5)
  WaitTime(0.5)
elseif GetQuestID() ~= -1 and GetQuestID() ~= 48 then
  SetMes(5)
  WaitTime(0.5)
elseif CheckGameFlag(914) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(914)
    OnGameFlag(916)
    SetQuestID(-1)
    SetQuestTown(-1)
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(914)
    SetQuestID(48)
    SetQuestTown(5)
  end
else
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(916) == false then
      SetMes(4)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
    end
    SetQuestID(48)
    SetQuestTown(5)
    OnGameFlag(914)
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(914)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
end
ClearTalkInfo()
UnloadMesData()
