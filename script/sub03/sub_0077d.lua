local local1 = {}
LoadMesData("s0077d.msg")
local1.CLIANT = SearchUnitID(20, 27)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("クレイ ", "Clay　", "Clay　", local1.CLIANT)
if GetQuestID() == 77 and CheckGameFlag(1587) == true and (GetJobLevel(0) < 40 and GetJob(0) == 1 or GetJob(0) ~= 1 and GetJob(0) ~= 8) then
  SetMes(12)
  WaitTime(0.5)
  OffGameFlag(1587)
  OnGameFlag(1589)
  SetQuestID(-1)
  SetQuestTown(-1)
elseif GetQuestID() ~= -1 and GetQuestID() ~= 77 then
  SetMes(11)
  WaitTime(0.5)
elseif CheckGameFlag(1587) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1587)
    OnGameFlag(1589)
    SetQuestID(-1)
    SetQuestTown(-1)
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(1587)
    SetQuestID(77)
    SetQuestTown(5)
  end
else
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(1589) == false then
      SetMes(4)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
    end
    SetQuestID(77)
    SetQuestTown(5)
    OnGameFlag(1587)
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1587)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
end
ClearTalkInfo()
UnloadMesData()
