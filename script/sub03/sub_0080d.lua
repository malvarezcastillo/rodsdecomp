local local1 = {}
LoadMesData("s0080d.msg")
local1.CLIANT = SearchUnitID(20, 25)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("ミーシャ ", "Misha　", "Misha　", local1.CLIANT)
if GetQuestID() == 80 and CheckGameFlag(1607) == true and (GetJobLevel(0) < 40 and GetJob(0) == 4 or GetJob(0) ~= 4 and GetJob(0) ~= 11) then
  SetMes(9)
  WaitTime(0.5)
  OffGameFlag(1607)
  OnGameFlag(1609)
  SetQuestID(-1)
  SetQuestTown(-1)
elseif GetQuestID() ~= -1 and GetQuestID() ~= 80 then
  SetMes(8)
  WaitTime(0.5)
elseif CheckGameFlag(1607) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1607)
    OnGameFlag(1609)
    SetQuestID(-1)
    SetQuestTown(-1)
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(1607)
    SetQuestID(80)
    SetQuestTown(5)
  end
else
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(1609) == false then
      SetMes(4)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
    end
    SetQuestID(80)
    SetQuestTown(5)
    OnGameFlag(1607)
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1607)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
end
ClearTalkInfo()
UnloadMesData()
