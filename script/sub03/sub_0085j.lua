local local1 = {}
LoadMesData("s0085j.msg")
local1.CLIANT = SearchUnitID(20, 8)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("ジャズ ", "Jazz　", "Jazz　", local1.CLIANT)
if GetQuestID() ~= -1 and GetQuestID() ~= 85 then
elseif CheckGameFlag(1781) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    SetMes(3)
    WaitTime(0.5)
    OffGameFlag(1781)
    OnGameFlag(1783)
    SetQuestID(-1)
    SetQuestTown(-1)
  else
    SetMes(4)
    WaitTime(0.5)
    SetMes(5)
    WaitTime(0.5)
    SetMes(6)
    WaitTime(0.5)
    SetMes(7)
    WaitTime(0.5)
    OnGameFlag(1781)
    SetQuestID(85)
    SetQuestTown(5)
  end
else
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(1783) == false then
      SetMes(8)
      WaitTime(0.5)
      SetMes(9)
      WaitTime(0.5)
      SetMes(10)
      WaitTime(0.5)
      SetMes(11)
      WaitTime(0.5)
      SetMes(12)
      WaitTime(0.5)
      SetMes(13)
      WaitTime(0.5)
      SetMes(14)
      WaitTime(0.5)
      SetMes(15)
      WaitTime(0.5)
      SetMes(16)
      WaitTime(0.5)
      SetMes(17)
      WaitTime(0.5)
      SetMes(18)
      WaitTime(0.5)
      do
        local local2 = 18
        n = local2
      end
      SetMes(33)
      WaitTime(0.5)
      SetMes(34)
      WaitTime(0.5)
    else
      SetMes(4)
      WaitTime(0.5)
      SetMes(5)
      WaitTime(0.5)
      SetMes(6)
      WaitTime(0.5)
      SetMes(7)
      WaitTime(0.5)
    end
    OnGameFlag(1781)
    SetQuestID(85)
    SetQuestTown(5)
  else
    SetMes(2)
    WaitTime(0.5)
    SetMes(3)
    WaitTime(0.5)
    OffGameFlag(1781)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
end
ClearTalkInfo()
UnloadMesData()
