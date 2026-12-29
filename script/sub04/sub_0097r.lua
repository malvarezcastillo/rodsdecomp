LoadMesData("s0097r.msg")
if GetQuestID() ~= -1 and GetQuestID() ~= 97 then
  SetMes(5)
  WaitTime(0.5)
elseif CheckGameFlag(1651) == true then
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1651)
    OnGameFlag(1653)
    if GetItemNum(22, 22) >= 1 then
      SubItem(22, 22, 1)
    end
    OffGameFlag(1654)
    OffGameFlag(1655)
    OffGameFlag(1656)
    SetQuestID(-1)
    SetQuestTown(-1)
  else
    SetMes(1)
    WaitTime(0.5)
  end
elseif CheckGameFlag(1650) == true and SearchPartyMember(1) == true and SearchPartyMember(4) == true then
  SetBranch(0)
  SetMes(3)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(4)
    WaitTime(0.5)
    OnGameFlag(1651)
    SetQuestID(97)
    SetQuestTown(5)
  else
    SetMes(2)
    WaitTime(0.5)
  end
else
  SetMes(6)
  WaitTime(0.5)
end
ClearTalkInfo()
UnloadMesData()
