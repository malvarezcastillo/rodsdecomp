local local1 = {}
local local2, local3, local4
LoadMesData("s0068d.msg")
local1.CLIANT = SearchUnitID(20, 88)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("パパン ", "Pippen　", "Pippen　", local1.CLIANT)
if GetQuestID() == 68 then
  if IsGuildMember(3) ~= true then
    SetMes(7)
    WaitTime(0.5)
    OffGameFlag(1427)
    OnGameFlag(1430)
    SetQuestID(-1)
    if GetItemNum(22, 20) >= 1 then
      SubItem(22, 20, 1)
    end
    OffGameFlag(1431)
    OffGameFlag(1432)
    SetQuestTown(-1)
  elseif SearchPartyMember(3) ~= true then
    SetMes(6)
    WaitTime(0.5)
  elseif CheckGameFlag(1428) == true then
    SetBranch(0)
    SetMes(1)
    WaitTime(0.5)
    if GetBranchResult() == 0 then
      SetMes(2)
      WaitTime(0.5)
      OffGameFlag(1428)
      OnGameFlag(1430)
      SetQuestID(-1)
      if GetItemNum(22, 20) >= 1 then
        SubItem(22, 20, 1)
      end
      OffGameFlag(1431)
      OffGameFlag(1432)
      SetQuestTown(-1)
    else
      SetMes(3)
      WaitTime(0.5)
      OnGameFlag(1428)
      SetQuestID(68)
      SetQuestTown(5)
    end
  end
elseif GetQuestID() == -1 then
  if SearchPartyMember(3) ~= true then
    SetMes(6)
    WaitTime(0.5)
  else
    SetBranch(0)
    SetMes(0)
    WaitTime(0.5)
    if GetBranchResult() == 0 then
      if CheckGameFlag(1430) == false then
        SetMes(4)
        WaitTime(0.5)
      else
        SetMes(3)
        WaitTime(0.5)
      end
      SetQuestID(68)
      SetQuestTown(5)
      OnGameFlag(1428)
    else
      SetMes(2)
      WaitTime(0.5)
      OffGameFlag(1428)
      SetQuestID(-1)
      SetQuestTown(-1)
    end
  end
else
  SetMes(5)
  WaitTime(0.5)
end
ClearTalkInfo()
UnloadMesData()
