do
  local local1 = {}
  local local2, local3, local4
  LoadMesData("s0063d.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1007-1021
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  DPRINT("before a setting npc")
  local1.OTTAR = SearchUnitID(20, 56)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("オッタル ", "Attar　", "Attar　", local1.OTTAR)
  if CheckGameFlag(1221) == true then
    SetBranch(0)
    SetMes(1)
    WaitTime(0.5)
    if GetBranchResult() == 0 then
      SetMes(2)
      WaitTime(0.5)
      SetMes(3)
      WaitTime(0.5)
      OffGameFlag(1221)
      OnGameFlag(1223)
    else
      SetMes(4)
      WaitTime(0.5)
      OnGameFlag(1221)
    end
  else
    SetBranch(0)
    SetMes(0)
    WaitTime(0.5)
    if GetBranchResult() == 0 then
      if CheckGameFlag(1223) == false then
        SetMes(5)
        WaitTime(0.5)
        SetMes(6)
        WaitTime(0.5)
        SetMes(7)
        WaitTime(0.5)
        SetMes(8)
        WaitTime(0.5)
        SetMes(9)
        WaitTime(0.5)
        SetMes(10)
        WaitTime(0.5)
        SetMes(11)
        WaitTime(0.5)
      else
        SetMes(4)
        WaitTime(0.5)
      end
      OnGameFlag(1221)
    else
      SetMes(2)
      WaitTime(0.5)
      SetMes(3)
      WaitTime(0.5)
      OffGameFlag(1221)
    end
  end
  ClearTalkInfo()
  UnloadMesData()
end
