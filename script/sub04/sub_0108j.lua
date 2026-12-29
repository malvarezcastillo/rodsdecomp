SetBgmVolume(0, 120)
Fadeout(true, true, 0, 60)
WaitFade()
OnGameFlag(4001)
OnGameFlag(4000)
do
  local local1 = {}

  local function MoveCameraToUnit(unit, duration) -- lines 1003-1005
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1007-1013
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc - 0.1 + -0.25)
  end

  local function local4(arg6) -- lines 1015-1018
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(arg6)
    SetCameraPos(local1.a, local1.b, local1.c - 0.2 + -0.25)
  end

  HideParty(1, true)
  HideParty(2, true)
  if SearchUnitID(20, 58) ~= -1 then
    SetUnitDisp(SearchUnitID(20, 58), false)
  end
  local1.camera = GetCameraDist()
  ChangeCameraDist(100, 1)
  WaitCameraDist()
  LoadMesData("s0108j.msg")
  local1.MER = LoadUnit(21, 6, 15, 5)
  LoadParts(local1.MER, 6, 2)
  local1.x, local1.y, local1.z = 4.5, 0.5078, -10.2
  SetUnitPos(0, local1.x - 0.3, local1.y, local1.z + 0.3)
  SetUnitPos(local1.MER, local1.x, local1.y, local1.z)
  SetUnitDir(local1.MER, 0)
  SetUnitDir(0, 2)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("商人", "Merchant　", "Merchant　", local1.MER)
  EventCameraMode()
  MoveCameraBetween(local1.BOSS, local1.MER, 1)
  WaitMoveCamera()
  Fadein(true, false, 60)
  WaitFade()
  PlayBgm(5)
  SetMes(0)
  WaitTime(0.5)
  StartAutoEmotion(local1.MER, 5, 1)
  PlaySe(54)
  WaitTime(1.2)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  OffGameFlag(4004)
  OffGameFlag(4001)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  OnGameFlag(638)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadMesData()
  HideParty(1, false)
  HideParty(2, false)
  if SearchUnitID(20, 58) ~= -1 then
    SetUnitDisp(SearchUnitID(20, 58), true)
  end
  UnloadUnit(local1.MER)
  ChangeScript("/script/sub04/sub_0108k.lbn")
  return
end
