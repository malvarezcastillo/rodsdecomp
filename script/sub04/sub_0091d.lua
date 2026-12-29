local local1 = {}
local local2, local3, local4
LoadMesData("s0091d.msg")
local1.KEY_SHARMAN = SearchUnitID(20, 78)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("不思議な女性", "Mysterious Woman　", "Mysterious Woman　", local1.KEY_SHARMAN)
if GetQuestID() ~= -1 and GetQuestID() ~= 91 then
  SetMes(5)
  WaitTime(0.5)
elseif CheckGameFlag(1834) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1834)
    OnGameFlag(1836)
    OffGameFlag(1839)
    OffGameFlag(1838)
    OffGameFlag(1837)
    SetQuestID(-1)
    SetQuestTown(-1)
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(1834)
    SetQuestID(91)
    SetQuestTown(5)
  end
else
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(1836) == false then
      SetMes(4)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
    end
    SetQuestID(91)
    SetQuestTown(5)
    OnGameFlag(1834)
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1834)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
end
ClearTalkInfo()
UnloadMesData()
