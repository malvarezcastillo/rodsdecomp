OnGameFlag(4015)
do
  local local1 = {}
  local1.x, local1.y, local1.z = 0

  local function MoveCameraToUnit(unit, duration) -- lines 1001-1005
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1009-1021
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.a = (local1.a + local1.aa) / 2
    local1.b = (local1.b + local1.bb) / 2
    local1.c = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  OnGameFlag(4000)
  OnGameFlag(4001)
  ChangeMap(18, 1, 0)
  DeleteAllEnemy()

  local function PlacePartyNearHero() -- lines 1045-1107
    Pass()
    local1.PT1 = GetChrType(1)
    local1.PT2 = GetChrType(2)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.dir = GetUnitDir(0)
    if local1.dir == 6 then
      local1.dir = 1
    end
    if local1.dir == 4 then
      local1.dir = 2
    end
    if local1.dir == 7 then
      local1.dir = 0
    end
    if local1.dir == 5 then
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

  local1.camera = GetCameraDist()
  ChangeCameraDist(150, 1)
  WaitCameraDist()
  LoadMesData("d0216.msg")
  HideParty(1, true)
  HideParty(2, true)
  DispExtraCharacter(false)
  local1.ax, local1.ay, local1.az = -4.05, 0.0078, -8.5
  local1.rx, local1.ry, local1.rz = -3.8499999999999996, 0.0078, -8.950000000000001
  local1.sx, local1.sy, local1.sz = -3.5999999999999996, 0.0078, -8.700000000000001
  SetUnitDir(0, 0)
  local1.rusifi = LoadUnit(2, 1)
  SetUnitDir(local1.rusifi, 0)
  local1.HEROINE = LoadUnit(1, 19)
  SetUnitDir(local1.HEROINE, 1)
  SetUnitPos(0, local1.ax + 0.4, local1.ay, local1.az - 0.1)
  SetUnitPos(local1.rusifi, local1.rx + 0.3, local1.ry, local1.rz - 0.1)
  SetUnitPos(local1.HEROINE, local1.sx + 0.2, local1.sy, local1.sz - 0.1)
  EventCameraMode()
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.rusifi)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  SetCameraPos(-4.5, 0.0078, -5.3)
  MoveCamera(390, -1.5, 0.0078, -5.3)
  Fadein(true, false, 60)
  WaitFade()
  Set2DEffect(true, 1)
  WaitFrame(240)
  Set2DEffect(true, 4)
  WaitFrame(60)
  Fadeout(true, false, 0, 30)
  WaitFade()
  ChangeCameraDist(120, 1)
  WaitTime(0.5)
  SetCameraPos(-3.8499999999999996, 0.0078, -8.9)
  Fadein(true, false, 30)
  SetEventMoveSpeedRate(0, 0.4)
  SetEventMoveSpeedRate(local1.HEROINE, 0.3)
  SetEventMoveSpeedRate(local1.rusifi, 0.4)
  MoveUnit(0, local1.ax, local1.ay, local1.az)
  MoveUnit(local1.rusifi, local1.rx, local1.ry, local1.rz)
  MoveUnit(local1.HEROINE, local1.sx, local1.sy, local1.sz)
  WaitMoveUnit(local1.HEROINE)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitDir(local1.HEROINE, 1)
  MoveCameraToUnit(0, 30)
  WaitMoveCamera()
  WaitMoveUnit(0)
  WaitTime(0.5)
  SetUnitDir(0, 3)
  WaitTime(0.6)
  SetUnitDir(0, 0)
  WaitTime(0.6)
  SetUnitDir(0, 5)
  WaitTime(0.6)
  SetUnitDir(0, 0)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  MoveCameraToUnit(local1.rusifi, 30)
  WaitMoveCamera()
  WaitTime(0.1)
  SetMes(1)
  WaitTime(0.5)
  SetUnitDir(0, 2)
  MoveCameraBetween(0, local1.rusifi, 30)
  WaitMoveCamera()
  WaitTime(0.1)
  StartEmotion(0, 1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  EndEmotion(0)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  SetUnitDir(0, 0)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  EndEmotion(0)
  WaitTime(0.5)
  SetEventMoveSpeedRate(0, 0.7)
  MoveUnit(0, -0.6, 0, 1, true)
  WaitTime(0.5)
  SetUnitDir(local1.HEROINE, 0)
  WaitTime(1)
  local1.x, local1.y, local1.z = GetUnitPos(local1.rusifi)
  MoveCamera(60, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(1)
  SetUnitDir(local1.rusifi, 3)
  WaitTime(1)
  StartEmotion(local1.rusifi, 10)
  WaitTime(1.5)
  EndEmotion(local1.rusifi)
  WaitTime(0.5)
  SetUnitDir(local1.HEROINE, 3)
  WaitTime(0.8)
  SetMes(5)
  WaitTime(0.5)
  MoveCamera(30, local1.x + 0.07, local1.y, local1.z + 0.15 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitDir(local1.rusifi, 1)
  WaitTime(0.5)
  StartAutoEmotion(local1.rusifi, 0, 0.7, 96, true)
  SetEventMoveSpeedRate(local1.rusifi, 0)
  SetUnitMotion(local1.rusifi, 0)
  SetUnitFixMotionFlag(local1.rusifi, false)
  local local5, local6, local7 = GetUnitPos(local1.rusifi)
  local local8 = 10
  while local8 > 0 do
    local5 = local5 - 0.01
    local7 = local7 - 0.01
    SetUnitPos(local1.rusifi, local5, 0.0078, local7)
    WaitFrame(1)
    local8 = local8 - 1
  end
  SetUnitMotion(local1.rusifi, 1)
  SetUnitFixMotionFlag(local1.rusifi, false)
  WaitTime(1)
  local1.x, local1.y, local1.z = GetUnitPos(local1.rusifi)
  MoveCamera(20, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  CharCameraMode(local1.rusifi)
  StartEmotion(local1.rusifi, 15, 96, false)
  SetUnitDir(local1.rusifi, 0)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.rusifi, 1)
  MoveCamera(30, -0.1, 0, 0.2, true)
  MoveUnit(local1.rusifi, -2, 0, 3.5, true)
  WaitTime(1.2)
  local1.x, local1.y, local1.z = GetUnitPos(local1.rusifi)
  EventCameraMode()
  SetCameraPos(local1.x, local1.y, local1.z + -0.25)
  SetUnitDir(0, 4)
  WaitTime(0.5)
  SetUnitDir(0, 3)
  SetUnitDir(local1.HEROINE, 0)
  WaitTime(0.2)
  SetUnitDir(0, 0)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveCamera(60, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  StartAutoEmotion(0, 1, 1)
  PlaySe(54)
  EndEmotion(local1.rusifi)
  WaitTime(2)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadMesData()
  PartyIn(0, 0)
  CharCameraMode(0)
  HideParty(1, false)
  HideParty(2, false)
  UnloadUnit(local1.rusifi)
  UnloadUnit(local1.HEROINE)
  ChangeCameraDist(local1.camera, 1)
  OnGameFlag(32)
  PlacePartyNearHero()
  DispExtraCharacter(true)
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
  OffGameFlag(4001)
end
