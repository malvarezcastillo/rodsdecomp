do
  local local1 = {}
  local1.x, local1.y, local1.z = 0

  local function GetMidpoint(unit1, unit2) -- lines 994-1000
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function ReadUnitPos(unit) -- lines 1002-1003
    local1.x, local1.y, local1.z = GetUnitPos(unit)
  end

  local function MoveCameraToUnit(unit, duration) -- lines 1005-1007
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1009-1015
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1017-1020
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  ChangeMap(0, 6, 0)
  local1.HEROINE = LoadUnit(1, 19)
  EventCameraMode()
  EventCameraMode()
  if CheckGameFlag(2116) == true then
    local1.UNITHERO = LoadUnit(21, 0, 1, 1)
  elseif CheckGameFlag(2117) == true then
    local1.UNITHERO = LoadUnit(21, 1, 1, 1)
  elseif CheckGameFlag(2118) == true then
    local1.UNITHERO = LoadUnit(21, 2, 1, 1)
  elseif CheckGameFlag(2119) == true then
    local1.UNITHERO = LoadUnit(21, 3, 1, 1)
  elseif CheckGameFlag(2120) == true then
    local1.UNITHERO = LoadUnit(21, 4, 1, 1)
  elseif CheckGameFlag(2121) == true then
    local1.UNITHERO = LoadUnit(21, 5, 1, 1)
  elseif CheckGameFlag(2122) == true then
    local1.UNITHERO = LoadUnit(21, 6, 1, 1)
  elseif CheckGameFlag(2123) == true then
    local1.UNITHERO = LoadUnit(21, 7, 1, 1)
  elseif CheckGameFlag(2124) == true then
    local1.UNITHERO = LoadUnit(21, 8, 1, 1)
  elseif CheckGameFlag(2125) == true then
    local1.UNITHERO = LoadUnit(21, 9, 1, 1)
  elseif CheckGameFlag(2126) == true then
    local1.UNITHERO = LoadUnit(21, 10, 1, 1)
  elseif CheckGameFlag(2127) == true then
    local1.UNITHERO = LoadUnit(21, 11, 1, 1)
  elseif CheckGameFlag(2128) == true then
    local1.UNITHERO = LoadUnit(21, 12, 1, 1)
  elseif CheckGameFlag(2129) == true then
    local1.UNITHERO = LoadUnit(21, 13, 1, 1)
  elseif CheckGameFlag(2130) == true then
    local1.UNITHERO = LoadUnit(21, 14, 1, 1)
  else
    local1.UNITHERO = LoadUnit(21, 0, 1, 1)
  end
  SetEventMoveSpeedRate(local1.UNITHERO, 0.7)
  SetEventMoveSpeedRate(local1.HEROINE, 0.7)
  SetUnitPos(0, 0, -0.5078, 0)
  SetUnitPos(local1.UNITHERO, -6.95, 1.0078, 6.22)
  SetUnitPos(local1.HEROINE, -7.23, 1.0078, 6.22)
  SetUnitDir(local1.UNITHERO, 2)
  SetUnitDir(local1.HEROINE, 1)
  local local7, local8, local9 = GetMidpoint(local1.UNITHERO, local1.HEROINE)
  SetCameraPos(local7, local8, local9 + -0.25)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", local1.UNITHERO)
  Set2DEffect(true, 0)
  Fadein(true, false, 30)
  WaitFade()
  LoadMesData("d1204.msg")
  WaitTime(1)
  StartAutoEmotion(local1.UNITHERO, 11, 1.5)
  WaitTime(2)
  SetMes(0)
  WaitTime(0.5)
  StartAutoEmotion(local1.HEROINE, 10, 1.5)
  WaitTime(2)
  SetMes(1)
  WaitTime(0.5)
  SetUnitDir(local1.UNITHERO, 0)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  StartAutoEmotion(local1.HEROINE, 29, 1)
  WaitTime(2.5)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  MoveUnit(local1.UNITHERO, -2, 0, -1, true)
  MoveUnit(local1.HEROINE, -2, 0, -1.2, true)
  MoveCamera(240, -2, 0, -1, true)
  WaitTime(0.5)
  StartAutoEmotion(local1.HEROINE, 2, 3)
  WaitTime(1.5)
  SetMes(6)
  WaitMoveUnit(local1.HEROINE)
  WaitTime(0.5)
  SetUnitDir(local1.HEROINE, 1)
  WaitTime(0.5)
  StartAutoEmotion(local1.HEROINE, 1, 1)
  WaitTime(1.5)
  SetMes(7)
  WaitTime(0.5)
  StartAutoEmotion(local1.HEROINE, 1, 1)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  StartAutoEmotion(local1.UNITHERO, 29, 1)
  WaitTime(1.5)
  SetMes(9)
  WaitTime(0.5)
  StartAutoEmotion(local1.HEROINE, 10, 1.5)
  WaitTime(2)
  SetMes(10)
  WaitTime(0.5)
  StartAutoEmotion(local1.UNITHERO, 1, 1)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  StartAutoEmotion(local1.HEROINE, 2, 1)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  StartAutoEmotion(local1.HEROINE, 2, 1)
  WaitTime(0.5)
  MoveUnit(local1.HEROINE, -2, 0, -2, true)
  WaitTime(1)
  local7, local8, local9 = GetUnitPos(local1.UNITHERO)
  MoveCamera(20, local7, local8, local9 + -0.25)
  WaitMoveCamera()
  WaitTime(1.5)
  SetMes(13)
  WaitTime(0.5)
  StartAutoEmotion(local1.UNITHERO, 11, 1.5)
  WaitTime(1.5)
  Fadeout(true, false, 1, 30)
  WaitFade()
  UnloadMesData()
  OffGameFlag(4000)
  ClearTalkInfo()
  UnloadUnit(local1.UNITHERO)
  UnloadUnit(local1.HEROINE)
  ChangeCameraDist(local1.camera, 1)
  WaitFrame(1)
  Set2DEffect(false)
  ChangeScript("/script/event/evt_1205.lbn")
  return
end
