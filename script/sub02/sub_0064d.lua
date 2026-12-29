local local1 = {}
LoadMesData("s0064d.msg")
local1.DAIKU = SearchUnitID(UNIT_NPC_2_M_SWORDMASTER)
OnGameFlag(4000)
if GetQuestID() ~= -1 and GetQuestID() ~= 64 then
  SetMes(5)
  WaitTime(0.5)
elseif CheckGameFlag(1334) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1334)
    OnGameFlag(1336)
    SetQuestID(-1)
    SetQuestTown(-1)
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(1334)
    SetQuestID(64)
    SetQuestTown(5)
  end
elseif SearchPartyMember(2) == true then
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(1336) == false then
      SetMes(4)
      WaitTime(0.5)
    else
      SetMes(4)
      WaitTime(0.5)
    end
    SetQuestID(64)
    SetQuestTown(5)
    OnGameFlag(1334)
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1334)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
else
  SetMes(6)
  WaitTime(0.5)
end
OffGameFlag(4000)
ClearTalkInfo()
UnloadMesData()
