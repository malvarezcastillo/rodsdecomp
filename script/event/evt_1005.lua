do
  local local1 = {}
  local1.x, local1.y, local1.z = 0

  local function MoveCameraToUnit(unit, duration) -- lines 999-1003
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1007-1019
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1023-1029
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveUnitBy(unit, distanceX, distanceZ, frames) -- lines 1033-1071
    SetUnitMotion(unit, 0)
    SetUnitFixMotionFlag(unit, false)
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    local1.cnt = frames
    while local1.cnt > 0 do
      local1.a = local1.a + distanceX / frames
      local1.c = local1.c + distanceZ / frames
      SetUnitPos(unit, local1.a, local1.b, local1.c)
      WaitFrame(1)
      local1.cnt = local1.cnt - 1
    end
    SetUnitMotion(unit, 1)
    SetUnitFixMotionFlag(unit, false)
  end

  local1.camera = GetCameraDist()
  ChangeMap(18, 2, 0)
  DeleteAllEnemy()
  LoadMesData("d0203.msg")
  OnGameFlag(4001)
  OnGameFlag(4000)
  WaitCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  EventCameraMode()
  HideParty(0, true)
  HideParty(1, true)
  HideParty(2, true)
  local1.boss = LoadUnit(19, 77)
  SetUnitPos(local1.boss, 3.49, 0.0078, -3)
  SetUnitDir(local1.boss, 0)
  if CheckGameFlag(2084) == true then
    local1.UNITHERO = LoadUnit(21, 0, 1, 1)
    LoadParts(local1.UNITHERO, 1, 4)
  elseif CheckGameFlag(2085) == true then
    local1.UNITHERO = LoadUnit(21, 1, 1, 1)
    LoadParts(local1.UNITHERO, 5, 4)
  elseif CheckGameFlag(2086) == true then
    local1.UNITHERO = LoadUnit(21, 2, 1, 1)
    LoadParts(local1.UNITHERO, 11, 4)
  elseif CheckGameFlag(2087) == true then
    local1.UNITHERO = LoadUnit(21, 3, 1, 1)
    LoadParts(local1.UNITHERO, 14, 4)
  elseif CheckGameFlag(2088) == true then
    local1.UNITHERO = LoadUnit(21, 4, 1, 1)
    LoadParts(local1.UNITHERO, 15, 4)
  elseif CheckGameFlag(2089) == true then
    local1.UNITHERO = LoadUnit(21, 5, 1, 1)
    LoadParts(local1.UNITHERO, 18, 4)
  elseif CheckGameFlag(2090) == true then
    local1.UNITHERO = LoadUnit(21, 6, 1, 1)
    LoadParts(local1.UNITHERO, 22, 4)
  elseif CheckGameFlag(2091) == true then
    local1.UNITHERO = LoadUnit(21, 7, 1, 1)
  elseif CheckGameFlag(2092) == true then
    local1.UNITHERO = LoadUnit(21, 8, 1, 1)
    LoadParts(local1.UNITHERO, 27, 4)
  elseif CheckGameFlag(2093) == true then
    local1.UNITHERO = LoadUnit(21, 9, 1, 1)
    LoadParts(local1.UNITHERO, 30, 4)
  elseif CheckGameFlag(2094) == true then
    local1.UNITHERO = LoadUnit(21, 10, 1, 1)
    LoadParts(local1.UNITHERO, 33, 4)
  elseif CheckGameFlag(2095) == true then
    local1.UNITHERO = LoadUnit(21, 11, 1, 1)
    LoadParts(local1.UNITHERO, 36, 4)
  elseif CheckGameFlag(2096) == true then
    local1.UNITHERO = LoadUnit(21, 12, 1, 1)
    LoadParts(local1.UNITHERO, 40, 4)
  elseif CheckGameFlag(2097) == true then
    local1.UNITHERO = LoadUnit(21, 13, 1, 1)
    LoadParts(local1.UNITHERO, 49, 4)
  elseif CheckGameFlag(2098) == true then
    local1.UNITHERO = LoadUnit(21, 14, 1, 1)
  else
    local1.UNITHERO = LoadUnit(21, 0, 1, 1)
    LoadParts(local1.UNITHERO, 1, 4)
  end
  if CheckGameFlag(2099) == true then
    local1.rusifi = LoadUnit(21, 1, 0, 5)
  else
    local1.rusifi = LoadUnit(21, 8, 0, 5)
  end
  SetUnitPos(local1.rusifi, 2.51, 0.0078, -2.39)
  SetUnitDir(local1.rusifi, 0)
  local1.HEROINE = LoadUnit(1, 19)
  LoadParts(local1.HEROINE, 108, 4)
  SetUnitPos(local1.HEROINE, 2.307, 0.0078, -2.58)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.rusifi)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", local1.UNITHERO)
  SetUnitDir(local1.UNITHERO, 3)
  SetUnitDir(local1.HEROINE, 1)
  SetUnitDir(local1.rusifi, 2)
  SetUnitMotion(local1.HEROINE, 9)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  SetUnitMotion(local1.rusifi, 9)
  SetUnitFixMotionFlag(local1.rusifi, false)
  local local6, local7, local8 = GetUnitPos(local1.rusifi)
  SetCameraPos(local6, local7, local8 + -0.25)
  SetUnitPos(local1.UNITHERO, 2.703, 0.0078, -2.269)
  Set2DEffect(true, 0)
  SetEventMoveSpeedRate(local1.UNITHERO, 0.8)
  SetEventMoveSpeedRate(local1.HEROINE, 0.7)
  SetEventMoveSpeedRate(local1.rusifi, 0.5)
  Fadein(true, false, 30)
  WaitFade()
  SetMes(14)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.rusifi)
  MoveUnit(local1.boss, local1.x + 0.7, local1.y, local1.z - 0.4)
  MoveCamera(30, 0.25, 0, -0.2, true)
  WaitTime(0.7)
  SetUnitDir(local1.HEROINE, 2)
  SetUnitDir(local1.UNITHERO, 2)
  SetUnitMotion(local1.HEROINE, 1)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  WaitTime(0.3)
  StartAutoEmotion(local1.UNITHERO, 0, 0.7, 96, true)
  StartAutoEmotion(local1.HEROINE, 0, 0.7)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.UNITHERO, 1.3)
  SetEventMoveSpeedRate(local1.HEROINE, 1.3)
  MoveUnit(local1.UNITHERO, 0.11, 0, -0.2, true)
  MoveUnit(local1.HEROINE, 0.3, 0, -0.11, true)
  WaitMoveUnit(local1.HEROINE)
  WaitMoveUnit(local1.UNITHERO)
  SetUnitMotion(local1.UNITHERO, 2)
  SetUnitFixMotionFlag(local1.UNITHERO, false)
  SetUnitMotion(local1.HEROINE, 2)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  WaitTime(0.5)
  local1.bx, local1.by, local1.bz = GetCameraPos()
  local1.x, local1.y, local1.z = GetUnitPos(local1.rusifi)
  local1.z = local1.z - 0.25
  MoveCamera(20, local1.x, local1.y, local1.z)
  WaitMoveCamera()
  StartAutoEmotion(local1.rusifi, 0, 0.7, 70, true, -15)
  WaitTime(0.5)
  SetMes(15)
  WaitTime(0.5)
  MoveCamera(10, local1.bx, local1.by, local1.bz + 0.1)
  WaitMoveCamera()
  SetMes(16)
  WaitTime(0.5)
  SetMes(17)
  WaitTime(0.5)
  SetMes(18)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.boss)
  local1.z = local1.z - 0.25
  MoveCamera(20, local1.x, local1.y, local1.z)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitMotion(local1.boss, 3)
  SetUnitFixMotionFlag(local1.boss, false)
  WaitTime(0.2)
  Fadeout(true, false, 1, 30)
  WaitFade()
  UnloadMesData()
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  HideParty(0, false)
  HideParty(1, false)
  HideParty(2, false)
  OffGameFlag(4000)
  Set2DEffect(false, 0)
  ChangeScript("/script/event/evt_1002.lbn")
  return
end
