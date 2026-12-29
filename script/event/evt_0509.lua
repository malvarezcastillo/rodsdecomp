do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 997-1053
    Pass()
    local1.PT1 = GetChrType(1)
    local1.PT2 = GetChrType(2)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.dir = GetUnitDir(0)
    if local1.dir == 6 then
      local1.dir = 1
    elseif local1.dir == 4 then
      local1.dir = 2
    elseif local1.dir == 7 then
      local1.dir = 0
    elseif local1.dir == 5 then
      local1.dir = 0
    end
    if local1.PT1 ~= -1 then
      local1.P1t = {
        0.2,
        -0.3,
        -0.2,
        -0.3,
        -0.2,
        0.3,
        0.2,
        0.3
      }
      SetUnitPos(1, local1.x + local1.P1t[local1.dir * 2 + 1], local1.y, local1.z + local1.P1t[local1.dir * 2 + 2])
      SetUnitDir(1, local1.dir)
    end
    if local1.PT2 ~= -1 then
      local1.P2t = {
        0.4,
        -0.15,
        -0.4,
        -0.15,
        -0.4,
        0.15,
        0.4,
        0.15
      }
      SetUnitPos(2, local1.x + local1.P2t[local1.dir * 2 + 1], local1.y, local1.z + local1.P2t[local1.dir * 2 + 2])
      SetUnitDir(2, local1.dir)
    end
  end

  local function GetMidpoint(unit1, unit2) -- lines 1057-1069
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.a = (local1.a + local1.aa) / 2
    local1.b = (local1.b + local1.bb) / 2
    local1.c = (local1.c + local1.cc) / 2
    return local1.a, local1.b, local1.c
  end

  local function MoveCameraToUnit(unit, duration) -- lines 1073-1077
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1081-1093
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.a = (local1.a + local1.aa) / 2
    local1.b = (local1.b + local1.bb) / 2
    local1.c = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function JumpUnit(unit, height) -- lines 1097-1119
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

  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  LoadMesData("d0509.msg")
  OnGameFlag(4001)
  ChangeMap(28, 0, 0)
  WaitTime(0.5)
  DeleteAllEnemy()
  local1.HEROINE = LoadUnit(20, 66)
  local1.LICIRU = LoadUnit(4, 19)
  SetUnitPos(local1.LICIRU, -15.03, 0.0078, -16.1)
  SetUnitPos(local1.HEROINE, -30, 0, 0)
  SetUnitPos(0, -30, 0, 0)
  SetUnitDir(0, 1)
  SetUnitDir(local1.HEROINE, 1)
  SetUnitDir(local1.LICIRU, 1)
  SetEventMoveSpeedRate(0, 0.8)
  SetEventMoveSpeedRate(local1.HEROINE, 0.8)
  SetEventMoveSpeedRate(local1.LICIRU, 0.7)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  SetUnitAlpha(local1.LICIRU, 0, 0)
  EventCameraMode()
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  SetCameraPos(local1.x, local1.y, local1.z + -0.25)
  WaitTime(0.5)
  HideParty(1, true)
  HideParty(2, true)
  Fadein(true, false, 60)
  WaitFade()
  SetUnitAlpha(local1.LICIRU, 1, 1)
  MoveUnit(local1.LICIRU, -14, 0.0078, -14.9)
  MoveCamera(60, -14.2, 0.0078, -15.15)
  WaitMoveUnit(local1.LICIRU)
  WaitTime(0.5)
  SetUnitPos(0, -15.33, 0.0078, -16.400000000000002)
  SetUnitPos(local1.HEROINE, -15.13, 0.0078, -16.1)
  SetUnitDir(local1.LICIRU, 3)
  MoveUnit(local1.HEROINE, -14.2, 0.0078, -14.63)
  WaitTime(0.5)
  MoveUnit(0, -14.4, 0.0078, -15.1)
  WaitMoveUnit(local1.HEROINE)
  WaitTime(0.1)
  SetUnitDir(local1.HEROINE, 3)
  WaitMoveUnit(0)
  WaitTime(1)
  SetMes(0)
  WaitTime(0.5)
  SetUnitMotion(local1.HEROINE, 6)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  SetMes(1)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  WaitTime(0.5)
  StartEmotion(local1.LICIRU, 10)
  WaitTime(0.5)
  SetUnitDir(local1.HEROINE, 2)
  WaitTime(1)
  EndEmotion(local1.LICIRU)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCameraBetween(local1.LICIRU, local1.HEROINE, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  SetUnitDir(local1.LICIRU, 0)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCameraToUnit(local1.LICIRU, 15)
  WaitMoveCamera()
  WaitTime(0.1)
  StartEmotion(local1.LICIRU, 22)
  JumpUnit(local1.LICIRU, 0.3)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  WaitTime(0.2)
  MoveCamera(30, -0.2, 0, 0, true)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitMotion(local1.HEROINE, 6)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  SetMes(6)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  EndEmotion(local1.LICIRU)
  MoveCameraToUnit(local1.LICIRU, 15)
  WaitMoveCamera()
  WaitTime(0.1)
  SetUnitDir(local1.LICIRU, 3)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  WaitTime(0.2)
  SetEventMoveSpeedRate(0, 0.5)
  MoveCamera(30, 0.1, 0, 0.1, true)
  MoveUnit(0, 0.2, 0, 0.3, true)
  MoveUnit(local1.HEROINE, 0.9, 0, 1.35, true)
  MoveUnit(local1.LICIRU, 0.9, 0, 1.35, true)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  CreateEffect(local1.x + 0.2, local1.y, local1.z, 2, 235)
  WaitMoveUnit(0)
  SetUnitDir(0, 6)
  StartAutoEmotion(0, 0, 1, 96, true)
  WaitTime(0.5)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitDir(0, 4)
  WaitTime(0.5)
  WaitTime(0.3)
  SetUnitDir(0, 2)
  WaitTime(0.3)
  SetUnitDir(0, 6)
  WaitTime(0.3)
  SetUnitDir(0, 1)
  MoveCamera(70, 0.2, 0, 0.2, true)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  SetUnitDir(local1.HEROINE, 3)
  SetUnitDir(local1.LICIRU, 3)
  local1.x, local1.y, local1.z = GetMidpoint(local1.HEROINE, local1.LICIRU)
  MoveCamera(40, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.1)
  JumpUnit(local1.LICIRU, 0.3)
  JumpUnit(local1.LICIRU, 0.3)
  SetMesAsync(11)
  WaitMes()
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.1)
  StartAutoEmotion(0, 0, 1, 96, true)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  SetEventMoveSpeedRate(0, 0.8)
  MoveUnit(0, 0.9, 0, 0.9, true)
  WaitTime(0.5)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.LICIRU)
  HideParty(1, false)
  HideParty(2, false)
  UnloadMesData()
  OffGameFlag(4000)
  PartyIn(0, 0)
  SetUnitDir(0, 1)
  PlacePartyNearHero()
  CharCameraMode(0)
  ChangeCameraDist(local1.camera, 1)
  OnGameFlag(11)
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4001)
end
