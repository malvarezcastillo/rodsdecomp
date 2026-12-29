local local1 = {}
LoadMesData("s0090d.msg")
local1.CLIANT = SearchUnitID(20, 11)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("騎士団長", "Commander　", "Commander　", local1.CLIANT)
if GetQuestID() ~= -1 and GetQuestID() ~= 90 then
  SetMes(5)
  WaitTime(0.5)
elseif CheckGameFlag(1844) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1844)
    OnGameFlag(1846)
    SetQuestID(-1)
    SetQuestTown(-1)
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(1844)
    SetQuestID(90)
    SetQuestTown(5)
  end
else
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(1846) == false then
      SetMes(4)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
    end
    SetQuestID(90)
    SetQuestTown(5)
    OnGameFlag(1844)
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1844)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
end
ClearTalkInfo()
UnloadMesData()
