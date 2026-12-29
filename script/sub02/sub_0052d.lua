local local1 = {}
local local2, local3, local4
LoadMesData("s0052d.msg")
local1.NATSUME = SearchUnitID(21, 19)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("ナツメ ", "Natsume　", "Natsume　", local1.NATSUME)
if GetQuestID() ~= -1 and GetQuestID() ~= 52 then
  SetMes(5)
  WaitTime(0.5)
elseif IsGuildMember(4) == false then
  SetMes(7)
  WaitTime(0.5)
  OffGameFlag(989)
  OnGameFlag(991)
  SetQuestID(-1)
  SetQuestTown(-1)
elseif SearchPartyMember(4) == false then
  SetMes(6)
  WaitTime(0.5)
  OffGameFlag(989)
  OnGameFlag(991)
  SetQuestID(-1)
  SetQuestTown(-1)
elseif CheckGameFlag(989) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(989)
    OnGameFlag(991)
    SetQuestID(-1)
    SetQuestTown(-1)
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(989)
    SetQuestID(52)
    SetQuestTown(5)
  end
else
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(991) == false then
      SetMes(4)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
    end
    SetQuestID(52)
    SetQuestTown(5)
    OnGameFlag(989)
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(989)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
end
