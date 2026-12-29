local local1 = {}
LoadMesData("s0107d.msg")
local1.CLIANT = SearchUnitID(20, 51)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("ミント ", "Mint 　", "Mint 　", local1.CLIANT)
if GetQuestID() ~= -1 and GetQuestID() ~= 107 then
  SetMes(5)
  WaitTime(0.5)
elseif CheckGameFlag(645) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(645)
    OnGameFlag(647)
    SetQuestID(-1)
    if GetItemNum(22, 23) >= 1 then
      SubItem(22, 23, 1)
    end
    OffGameFlag(648)
    OffGameFlag(649)
    SetQuestTown(-1)
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(645)
    SetQuestID(107)
    SetQuestTown(5)
  end
else
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(647) == false then
      SetMes(4)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
    end
    SetQuestID(107)
    SetQuestTown(5)
    OnGameFlag(645)
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(645)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
end
ClearTalkInfo()
UnloadMesData()
