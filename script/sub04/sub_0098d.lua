local local1 = {}
LoadMesData("s0098d.msg")
local1.BOY = SearchUnitID(20, 7)
RegistTalkInfoL("青年", "Young Man　", "Young Man　", local1.BOY)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
if GetQuestID() ~= -1 and GetQuestID() ~= 98 then
  SetMes(5)
  WaitTime(0.5)
elseif CheckGameFlag(1340) == true and CheckGameFlag(1341) == false then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1340)
    OnGameFlag(1343)
    SetQuestID(-1)
    SetQuestTown(5)
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(1340)
    SetQuestID(98)
    SetQuestTown(5)
  end
elseif SearchPartyMember(1) == true and SearchPartyMember(3) == true then
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(1343) == false then
      SetMes(4)
      WaitTime(0.5)
    else
      SetMes(4)
      WaitTime(0.5)
    end
    SetQuestID(98)
    SetQuestTown(5)
    OnGameFlag(1340)
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1340)
    SetQuestID(-1)
    SetQuestTown(5)
  end
else
  SetMes(6)
  WaitTime(0.5)
end
ClearTalkInfo()
UnloadMesData()
