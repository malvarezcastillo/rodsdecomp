do
  local local1 = {}

  local function GetMidpoint(unit1, unit2) -- lines 992-998
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  ChangeMap(35, 7, 0)
  ChangeCameraDist(130)
  LoadMesData("d0109.msg")
  local local3 = LoadUnit(20, 66)
  SetUnitPos(local3, 10, 0.0078, 7.5)
  SetUnitPos(0, 9.6, 0.0078, 7.1)
  SetUnitDir(0, 1)
  SetUnitDir(local3, 3)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local3)
  HideParty(1, true)
  HideParty(2, true)
  EventCameraMode()
  local local4, local5, local6 = GetMidpoint(0, local3)
  SetCameraPos(local4, local5, local6 + -0.25)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadMesData()
  ClearTalkInfo()
  ChangeCameraDist(197)
  UnloadUnit(local3)
  OnGameFlag(31)
  HideParty(1, false)
  HideParty(2, false)
  CharCameraMode(0)
  Fadein(true, true, 60)
  WaitFade()
end
