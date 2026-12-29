local local1 = {}
LoadMesData("s0035d.msg")
local1.CLIANT = SearchUnitID(20, 15)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("親方", "Boss　", "Boss　", local1.CLIANT, 130, 0)
if GetQuestID() ~= -1 and GetQuestID() ~= 35 then
  SetMes(5)
  WaitTime(0.5)
elseif CheckGameFlag(741) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(741)
    OnGameFlag(746)
    SetQuestID(-1)
    SetQuestTown(-1)
  else
    SetMes(4)
    WaitTime(0.5)
    OnGameFlag(741)
    SetQuestID(35)
    SetQuestTown(5)
  end
else
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(746) == false then
      SetMes(3)
      WaitTime(0.5)
      SetMes(4)
      WaitTime(0.5)
    else
      SetMes(4)
      WaitTime(0.5)
    end
    SetQuestID(35)
    SetQuestTown(5)
    OnGameFlag(741)
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(741)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
end
ClearTalkInfo()
UnloadMesData()
