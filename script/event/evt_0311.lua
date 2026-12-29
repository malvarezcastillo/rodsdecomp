do
  local local1 = {}

  local function MoveCameraToUnit(unit, duration) -- lines 993-995
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 997-1003
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1005-1008
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  LoadMesData("d0311.msg")
  local1.UNITHERO = SearchUnitID(0)
  local1.OTTAL = SearchUnitID(20, 56)
  local1.DK = SearchUnitID(19, 81)
  local1.DK2 = LoadUnit(19, 81)
  SetUnitDir(local1.DK2, 0)
  SetUnitAlpha(local1.DK2, 0, 0.016666666666666666)
  SetUnitPos(local1.DK2, 0, -1, 0)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", local1.UNITHERO, 50)
  WaitTime(0.5)
  MoveCameraToUnit(local1.DK, 10)
  WaitMoveCamera()
  WaitTime(0.1)
  local1.x, local1.y, local1.z = GetUnitPos(local1.UNITHERO)
  SetUnitPos(local1.DK2, local1.x + 0.25, local1.y, local1.z - 0.25)
  SetUnitAlpha(local1.DK, 0, 0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.DK)
  PlaySe(139)
  local1.add = 0
  for local5 = 0, 15 do
    local1.add = local1.add + local5 * 0.003
    SetUnitPos(local1.DK, local1.x + local1.add, local1.y, local1.z - local1.add)
    WaitFrame(1)
    local1.add = local1.add * -1
    SetUnitPos(local1.DK, local1.x + local1.add, local1.y, local1.z - local1.add)
    WaitFrame(1)
    local1.add = local1.add * -1
  end
  MoveCameraToUnit(local1.UNITHERO, 10)
  StartEmotion(local1.UNITHERO, 0, 96, true)
  WaitTime(0.5)
  PlaySe(398)
  SetUnitMotion(local1.DK2, 3)
  SetUnitFixMotionFlag(local1.DK2, false)
  WaitTime(0.4)
  local1.x, local1.y, local1.z = GetUnitPos(local1.UNITHERO)
  CreateEffect(local1.x + 0.07, local1.y + 0.3, local1.z - 0.07, 2, 179)
  Fadeout(true, false, 1, 1)
  WaitFade()
  SetUnitAlpha(local1.DK2, 1, 0.016666666666666666)
  EndEmotion(local1.UNITHERO)
  Fadein(true, false, 10)
  ShakeCamera(10, 0.5)
  MoveCamera(15, -0.1, 0, 0.5, true)
  SetMesAsync(0)
  SetUnitDir(local1.UNITHERO, 2)
  SetUnitMotion(local1.UNITHERO, 7)
  SetUnitFixMotionFlag(local1.UNITHERO, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.UNITHERO)
  local1.cnt = 10
  while local1.cnt > 0 do
    local1.x = local1.x - 0.04
    local1.z = local1.z + 0.06
    SetUnitPos(local1.UNITHERO, local1.x, local1.y, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetUnitDir(local1.UNITHERO, 0)
  SetUnitMotion(local1.UNITHERO, 7)
  SetUnitFixMotionFlag(local1.UNITHERO, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.UNITHERO)
  CreateEffect(local1.x, local1.y, local1.z, 2, 244)
  PlaySe(28, 80)
  local1.x, local1.y, local1.z = GetUnitPos(local1.UNITHERO)
  local1.cnt = 20
  while local1.cnt > 0 do
    local1.x = local1.x + 0.004
    local1.z = local1.z - 0.006
    SetUnitPos(local1.UNITHERO, local1.x, local1.y + 0.05, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetUnitMotion(local1.UNITHERO, 8)
  SetUnitFixMotionFlag(local1.UNITHERO, false)
  WaitMes()
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.UNITHERO)
  MoveCamera(60, local1.x, local1.y, local1.z + -0.25 + 0.3)
  WaitMoveCamera()
  StopBgm(180)
  WaitTime(0.5)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.DK2, 0.2)
  MoveUnit(local1.DK2, -0.5, 0, -1, true)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  PlaySe(393)
  WaitTime(0.5)
  WaitTime(0.2)
  PlaySe(86, 64)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  Fadeout(true, false, 1, 120)
  WaitFade()
  WaitTime(1)
  UnloadUnit(local1.DK)
  UnloadUnit(local1.DK2)
  UnloadUnit(local1.OTTAL)
  UnloadUnit(local1.UNITHERO)
  HideParty(0, false)
  UnloadMesData()
  ClearTalkInfo()
  PartyIn(0, 0)
  CharCameraMode(0)
  ChangeCameraDist(GetWorkValue(0), 1)
  WaitCameraDist()
  OnGameFlag(83)
  ChangeScript("/script/event/evt_0312.lbn")
  return
end
