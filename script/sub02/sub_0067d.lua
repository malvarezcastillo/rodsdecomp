local local1 = {}
LoadMesData("s0067d.msg")
local1.CLIANT = SearchUnitID(20, 1)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("マーガレット ", "Margaret　", "Margaret　", local1.CLIANT)
if GetQuestID() == 67 then
  if IsGuildMember(4) ~= true then
    SetMes(7)
    WaitTime(0.5)
    OffGameFlag(1421)
    OnGameFlag(1423)
    SetQuestID(-1)
    if GetItemNum(22, 19) >= 1 then
      SubItem(22, 19, 1)
    end
    OffGameFlag(1424)
    SetQuestTown(-1)
  elseif SearchPartyMember(4) ~= true then
    SetMes(6)
    WaitTime(0.5)
  elseif CheckGameFlag(1421) == true then
    SetBranch(0)
    SetMes(1)
    WaitTime(0.5)
    if GetBranchResult() == 0 then
      SetMes(2)
      WaitTime(0.5)
      OffGameFlag(1421)
      OnGameFlag(1423)
      SetQuestID(-1)
      if GetItemNum(22, 19) >= 1 then
        SubItem(22, 19, 1)
      end
      OffGameFlag(1424)
      SetQuestTown(-1)
    else
      SetMes(3)
      WaitTime(0.5)
      OnGameFlag(1421)
      SetQuestID(67)
      SetQuestTown(5)
    end
  end
elseif GetQuestID() == -1 then
  if SearchPartyMember(4) ~= true then
    SetMes(6)
    WaitTime(0.5)
  else
    SetBranch(0)
    SetMes(0)
    WaitTime(0.5)
    if GetBranchResult() == 0 then
      if CheckGameFlag(1423) == false then
        SetMes(4)
        WaitTime(0.5)
      else
        SetMes(3)
        WaitTime(0.5)
      end
      SetQuestID(67)
      SetQuestTown(5)
      OnGameFlag(1421)
    else
      SetMes(2)
      WaitTime(0.5)
      OffGameFlag(1421)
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
