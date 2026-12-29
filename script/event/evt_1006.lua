do
  local local1 = {}

  local function GetMidpoint(unit1, unit2) -- lines 999-1011
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function JumpUnit(unit, height) -- lines 1015-1037
    local1.t = {
      0.1,
      0.09,
      0.08,
      0.07,
      0.06,
      0.05,
      0.04,
      0.03,
      0.02,
      0.01,
      0,
      -0.01,
      -0.02,
      -0.03,
      -0.04,
      -0.05,
      -0.06,
      -0.07,
      -0.08,
      -0.09,
      -0.1
    }
    local1.cnt = 1
    local1.py = 0
    local1.jx, local1.jy, local1.jz = GetUnitOffset(unit)
    while local1.cnt < 22 do
      local1.py = local1.py + local1.t[local1.cnt] * 0.5 * height
      SetUnitOffset(unit, local1.jx, local1.jy + local1.py, local1.jz)
      local1.cnt = local1.cnt + 1
      WaitFrame(1)
    end
  end

  local function TurnToUnit(unit, target) -- lines 1041-1071
    local1.x1, local1.y1, local1.z1 = GetUnitPos(unit)
    local1.x2, local1.y2, local1.z2 = GetUnitPos(target)
    if local1.z1 <= local1.z2 then
      if local1.x1 <= local1.x2 then
        SetUnitDir(unit, 1)
      else
        SetUnitDir(unit, 0)
      end
    elseif local1.x1 <= local1.x2 then
      SetUnitDir(unit, 2)
    else
      SetUnitDir(unit, 3)
    end
  end

  local1.camera = GetCameraDist()
  ChangeMap(29, 5, 0)
  WaitTime(0.5)
  OnGameFlag(4001)
  OnGameFlag(4000)
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  LoadMesData("d0418.msg")
  HideParty(1, true)
  HideParty(2, true)
  if CheckGameFlag(2100) == true then
    local1.UNITHERO = LoadUnit(21, 0, 1, 1)
  elseif CheckGameFlag(2101) == true then
    local1.UNITHERO = LoadUnit(21, 1, 1, 1)
  elseif CheckGameFlag(2102) == true then
    local1.UNITHERO = LoadUnit(21, 2, 1, 1)
  elseif CheckGameFlag(2103) == true then
    local1.UNITHERO = LoadUnit(21, 3, 1, 1)
  elseif CheckGameFlag(2104) == true then
    local1.UNITHERO = LoadUnit(21, 4, 1, 1)
  elseif CheckGameFlag(2105) == true then
    local1.UNITHERO = LoadUnit(21, 5, 1, 1)
  elseif CheckGameFlag(2106) == true then
    local1.UNITHERO = LoadUnit(21, 6, 1, 1)
  elseif CheckGameFlag(2107) == true then
    local1.UNITHERO = LoadUnit(21, 7, 1, 1)
  elseif CheckGameFlag(2108) == true then
    local1.UNITHERO = LoadUnit(21, 8, 1, 1)
  elseif CheckGameFlag(2109) == true then
    local1.UNITHERO = LoadUnit(21, 9, 1, 1)
  elseif CheckGameFlag(2110) == true then
    local1.UNITHERO = LoadUnit(21, 10, 1, 1)
  elseif CheckGameFlag(2111) == true then
    local1.UNITHERO = LoadUnit(21, 11, 1, 1)
  elseif CheckGameFlag(2112) == true then
    local1.UNITHERO = LoadUnit(21, 12, 1, 1)
  elseif CheckGameFlag(2113) == true then
    local1.UNITHERO = LoadUnit(21, 13, 1, 1)
  elseif CheckGameFlag(2114) == true then
    local1.UNITHERO = LoadUnit(21, 14, 1, 1)
  else
    local1.UNITHERO = LoadUnit(21, 0, 1, 1)
  end
  if CheckGameFlag(2115) == true then
    local1.LICIRU = LoadUnit(21, 19, 28, 15)
  else
    local1.LICIRU = LoadUnit(21, 26, 28, 15)
  end
  local1.HEROINE = LoadUnit(1, 66)
  SetUnitPos(local1.UNITHERO, 5.567, 0.0078, -4.5)
  SetUnitPos(local1.HEROINE, 5.84, 0.0078, -4.25)
  SetUnitPos(local1.LICIRU, 5.35, 0.0078, -4.82)
  TurnToUnit(local1.UNITHERO, local1.LICIRU)
  TurnToUnit(local1.HEROINE, local1.LICIRU)
  TurnToUnit(local1.LICIRU, local1.UNITHERO)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", local1.UNITHERO)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  SetEventMoveSpeedRate(local1.LICIRU, 0.5)
  EventCameraMode()
  local1.x, local1.y, local1.z = GetMidpoint(local1.UNITHERO, local1.LICIRU)
  SetCameraPos(local1.x, local1.y, local1.z + -0.25)
  Set2DEffect(true, 0)
  Fadein(true, false, 30)
  WaitFade()
  WaitTime(1)
  JumpUnit(local1.LICIRU, 0.6)
  JumpUnit(local1.LICIRU, 0.6)
  JumpUnit(local1.LICIRU, 0.6)
  StartAutoEmotion(local1.LICIRU, 22, 2)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  StartAutoEmotion(local1.UNITHERO, 17, 1)
  PlaySe(53)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  MoveCamera(20, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  CharCameraMode(local1.LICIRU)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.LICIRU, 0.25)
  MoveUnit(local1.LICIRU, -0.15, 0, -0.15, true)
  WaitMoveUnit(local1.LICIRU)
  WaitTime(1)
  SetUnitMotion(local1.LICIRU, 9)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  WaitTime(1)
  StartEmotion(local1.LICIRU, 24, 70)
  WaitTime(1)
  SetMes(13)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetMidpoint(local1.UNITHERO, local1.LICIRU)
  MoveCamera(40, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(1)
  SetMes(14)
  WaitTime(1)
  Fadeout(true, false, 1, 30)
  WaitFade()
  UnloadMesData()
  LoadMesData("d0419.msg")
  SetUnitPos(local1.UNITHERO, 5.3, 0.0078, -4.5)
  SetUnitPos(local1.HEROINE, 5.5, 0.0078, -4.925)
  SetUnitPos(local1.LICIRU, 4.9, 0.0078, -4.85)
  SetUnitDir(local1.UNITHERO, 3)
  SetUnitDir(local1.HEROINE, 0)
  SetUnitDir(local1.LICIRU, 3)
  SetUnitMotion(local1.LICIRU, 9)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  SetEventMoveSpeedRate(local1.LICIRU, 0.4)
  EventCameraMode()
  SetCameraPos(5.15, 0.0078, -5)
  EndEmotion(local1.LICIRU)
  WaitTime(1)
  Fadein(true, false, 30)
  WaitFade()
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetMidpoint(local1.UNITHERO, local1.LICIRU)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(0)
  WaitTime(0.5)
  SetUnitMotion(local1.LICIRU, 1)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  WaitTime(0.5)
  for local5 = 0, 1 do
    SetUnitDir(local1.LICIRU, 2)
    WaitFrame(5)
    SetUnitDir(local1.LICIRU, 3)
    WaitFrame(5)
  end
  WaitTime(0.5)
  SetUnitDir(local1.LICIRU, 1)
  WaitTime(0.5)
  StartEmotion(local1.LICIRU, 29)
  WaitTime(1)
  EndEmotion(local1.LICIRU)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  StartEmotion(local1.UNITHERO, 18)
  WaitTime(1)
  EndEmotion(local1.UNITHERO)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  CharCameraMode(local1.LICIRU)
  WaitTime(0.2)
  StartAutoEmotion(local1.LICIRU, 2, 1)
  WaitTime(0.5)
  MoveUnit(local1.LICIRU, 0.1, 0, 0.1, true)
  WaitMoveUnit(local1.LICIRU)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  EventCameraMode()
  SetCameraPos(local1.x, local1.y, local1.z + -0.25)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  Fadeout(true, false, 1, 30)
  WaitFade()
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  OffGameFlag(4000)
  Set2DEffect(false, 0)
  ChangeScript("/script/event/evt_1003.lbn")
  return
end
