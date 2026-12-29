do
  local local1 = {}
  local local2, local3, local4
  SetBgmVolume(0, 120)
  LoadMesData("s0088d.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1011-1025
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  DPRINT("before a setting npc")
  local1.AINE = SearchUnitID(20, 8)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("アレン ", "Allen　", "Allen　", local1.AINE)
  if CheckGameFlag(1841) == true then
    SetBranch(0)
    SetMes(1)
    WaitTime(0.5)
    if GetBranchResult() == 0 then
      SetMes(2)
      WaitTime(0.5)
      SetMes(3)
      WaitTime(0.5)
      OffGameFlag(1841)
      OnGameFlag(1843)
    else
      SetMes(4)
      WaitTime(0.5)
      OnGameFlag(1841)
    end
  else
    SetBranch(0)
    SetMes(0)
    WaitTime(0.5)
    if GetBranchResult() == 0 then
      if CheckGameFlag(1843) == false then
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
      OnGameFlag(1841)
    else
      SetMes(2)
      WaitTime(0.5)
      SetMes(3)
      WaitTime(0.5)
      OffGameFlag(1841)
    end
  end
  ClearTalkInfo()
  UnloadMesData()
end
