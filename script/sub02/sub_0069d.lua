local local1 = {}
local local2, local3, local4
LoadMesData("s0069d.msg")
local1.CLIANT = SearchUnitID(20, 29)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("タンク ", "Tank　", "Tank　", local1.CLIANT)
if GetQuestID() == 69 then
  if IsGuildMember(2) ~= true then
    SetMes(7)
    WaitTime(0.5)
    OffGameFlag(1436)
    OnGameFlag(1438)
    SetQuestID(-1)
    SetQuestTown(-1)
  elseif SearchPartyMember(2) ~= true then
    SetMes(6)
    WaitTime(0.5)
  elseif CheckGameFlag(1436) == true then
    SetBranch(0)
    SetMes(1)
    WaitTime(0.5)
    if GetBranchResult() == 0 then
      SetMes(2)
      WaitTime(0.5)
      OffGameFlag(1436)
      OnGameFlag(1438)
      SetQuestID(-1)
      SetQuestTown(-1)
    else
      SetMes(3)
      WaitTime(0.5)
      OnGameFlag(1436)
      SetQuestID(69)
      SetQuestTown(5)
    end
  end
elseif GetQuestID() == -1 then
  if SearchPartyMember(2) ~= true then
    SetMes(6)
    WaitTime(0.5)
  else
    SetBranch(0)
    SetMes(0)
    WaitTime(0.5)
    if GetBranchResult() == 0 then
      if CheckGameFlag(1438) == false then
        SetMes(4)
        WaitTime(0.5)
      else
        SetMes(3)
        WaitTime(0.5)
      end
      SetQuestID(69)
      SetQuestTown(5)
      OnGameFlag(1436)
    else
      SetMes(2)
      WaitTime(0.5)
      OffGameFlag(1436)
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
