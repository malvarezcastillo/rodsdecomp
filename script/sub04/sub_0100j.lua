local local1 = {}
LoadMesData("s0100j.msg")
local1.KEY_SHARMAN = SearchUnitID(20, 51)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("不思議な女性", "Mysterious Woman　", "Mysterious Woman　", local1.KEY_SHARMAN)
if GetQuestID() ~= -1 and GetQuestID() ~= 100 then
elseif CheckGameFlag(1860) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1860)
    OnGameFlag(1862)
    SetQuestID(-1)
    SetQuestTown(-1)
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(1860)
    SetQuestID(100)
    SetQuestTown(5)
  end
else
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(1862) == false then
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
    OnGameFlag(1860)
    SetQuestID(100)
    SetQuestTown(5)
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1860)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
end
ClearTalkInfo()
UnloadMesData()
