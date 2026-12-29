local local1 = {}
LoadMesData("s0056d.msg")
local1.MAGICMAN = SearchUnitID(20, 88)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("マジシャン ", "Magician　", "Magician　", local1.MAGICMAN)
DPRINT(GetQuestID())
if GetQuestID() ~= -1 and GetQuestID() ~= 56 then
  SetMes(4)
  WaitTime(0.5)
elseif CheckGameFlag(1323) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1323)
    OnGameFlag(1325)
    SetQuestID(-1)
    SetQuestTown(-1)
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(1323)
    SetQuestID(56)
    SetQuestTown(5)
  end
elseif SearchPartyMember(4) and SearchPartyMember(1) then
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(1325) == false then
      SetMes(3)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
    end
    SetQuestID(56)
    SetQuestTown(5)
    OnGameFlag(1323)
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1323)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
else
  SetMes(5)
  WaitTime(0.5)
end
ClearTalkInfo()
UnloadMesData()
