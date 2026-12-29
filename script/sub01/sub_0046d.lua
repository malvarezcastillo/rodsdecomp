local local1 = {}
LoadMesData("s0046d.msg")
local1.CLIANT = SearchUnitID(1, 8)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.CLIANT)
if CheckGameFlag(852) == true and GetQuestID() ~= -1 and GetQuestID() ~= 46 then
  SetMes(5)
  WaitTime(0.5)
elseif CheckGameFlag(853) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(853)
    OffGameFlag(856)
    OnGameFlag(855)
    SetQuestID(-1)
    SetQuestTown(-1)
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(853)
    SetQuestID(46)
    SetQuestTown(5)
  end
else
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(855) == false then
      SetMes(4)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
    end
    SetQuestID(46)
    SetQuestTown(5)
    OnGameFlag(853)
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(853)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
end
ClearTalkInfo()
UnloadMesData()
