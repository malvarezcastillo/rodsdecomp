OnGameFlag(4015)
ChangeMap(27, 3, 0)
Fadeout(false, true, 0, 60)
WaitFade()
do
  local local1 = {}

  local function JumpUnit(unit, height) -- lines 1000-1011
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

  local function MoveCameraToUnit(unit, duration) -- lines 1013-1015
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1017-1023
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function PlacePartyNearHero() -- lines 1026-1057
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
  ChangeCameraDist(130, 1)
  WaitFrame(1)
  HideParty(1, true)
  HideParty(2, true)
  LoadMesData("d0315.msg")
  OnGameFlag(4001)
  OnGameFlag(4000)
  local1.HEROINE = LoadUnit(20, 66)
  local1.rusifi = LoadUnit(2, 1, 0)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.rusifi)
  local1.x, local1.y, local1.z = 10.75, 0.5078, -11.7
  SetUnitPos(0, local1.x - 0.5 + 0.8, local1.y, local1.z + 0.2 - 0.1)
  SetUnitPos(local1.HEROINE, local1.x + 0.9, local1.y, local1.z)
  SetUnitPos(local1.rusifi, local1.x - 0.2 + 0.8, local1.y, local1.z + 0.5 - 0.3)
  SetUnitDir(0, 2)
  SetUnitDir(local1.HEROINE, 2)
  SetUnitDir(local1.rusifi, 2)
  EventCameraMode()
  SetCameraPos(local1.x - 0.35, local1.y, local1.z + 0.35 + -0.25 - 1)
  DeleteAllEnemy()
  Fadein(true, false, 60)
  MoveCamera(150, local1.x - 0.35, local1.y, local1.z + 0.35 + -0.25)
  SetEventMoveSpeedRate(0, 0.4)
  SetEventMoveSpeedRate(local1.HEROINE, 0.3)
  SetEventMoveSpeedRate(local1.rusifi, 0.4)
  MoveUnit(0, local1.x - 0.5, local1.y, local1.z + 0.2)
  MoveUnit(local1.HEROINE, local1.x - 0.1, local1.y, local1.z)
  MoveUnit(local1.rusifi, local1.x - 0.2, local1.y, local1.z + 0.5)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  SetUnitDir(local1.rusifi, 1)
  WaitTime(0.7)
  SetUnitDir(local1.rusifi, 0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetUnitDir(0, 3)
  StartEmotion(0, 5, 96, false)
  PlaySe(55)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  EndEmotion(0)
  MoveUnit(local1.rusifi, -0.15, 0, 0.15, true)
  MoveCamera(30, 0, 0, 0.3, true)
  SetMes(3)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitDir(0, 7)
  MoveCamera(30, 0, 0, -0.35, true)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(4)
  WaitTime(0.5)
  StopBgm(60)
  StartAutoEmotion(local1.rusifi, 0, 0.7, 96, true)
  SetUnitDir(local1.rusifi, 3)
  JumpUnit(local1.rusifi, 0.5)
  SetMes(5)
  WaitTime(0.5)
  StartEmotion(local1.rusifi, 15, 96, false)
  MoveCameraToUnit(local1.rusifi, 10)
  WaitMoveCamera()
  WaitTime(0.1)
  PlayBgm(15)
  SetMes(6)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  MoveCameraBetween(0, local1.rusifi, 30)
  WaitMoveCamera()
  WaitTime(0.1)
  StartEmotion(0, 1)
  PlaySe(54)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  WaitTime(0.5)
  EndEmotion(local1.rusifi)
  EndEmotion(0)
  SetUnitDir(local1.rusifi, 1)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCameraToUnit(local1.rusifi, 45)
  WaitMoveCamera()
  WaitTime(0.5)
  StartEmotion(local1.rusifi, 5)
  PlaySe(55)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCameraBetween(0, local1.rusifi, 60)
  WaitTime(0.5)
  StartEmotion(0, 10)
  WaitTime(1.5)
  EndEmotion(0)
  WaitTime(0.5)
  StartEmotion(0, 6, 96, true)
  PlaySe(53)
  WaitTime(0.5)
  WaitTime(0.5)
  EndEmotion(0)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  EndEmotion(local1.rusifi)
  MoveCameraToUnit(local1.rusifi, 10)
  WaitMoveCamera()
  StartAutoEmotion(local1.rusifi, 0, 0.7, 96, true)
  SetUnitDir(local1.rusifi, 3)
  local1.x, local1.y, local1.z = GetUnitPos(local1.rusifi)
  local1.cnt = 8
  while local1.cnt > 0 do
    local1.x = local1.x + 0.008
    local1.z = local1.z + 0.016
    SetUnitPos(local1.rusifi, local1.x, local1.y, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  WaitTime(0.5)
  WaitTime(0.5)
  StartEmotion(local1.rusifi, 15, 96, false)
  SetUnitDir(local1.rusifi, 0)
  WaitTime(0.5)
  SetMesAsync(12)
  MoveCamera(30, -0.25, 0, 0.1, true)
  WaitTime(0.4)
  SetEventMoveSpeedRate(local1.rusifi, 1)
  MoveUnit(local1.rusifi, -0.5, 0, 0.15, true)
  WaitMoveUnit(local1.rusifi)
  SetUnitDir(local1.rusifi, 2)
  SetUnitDir(0, 0)
  WaitMes()
  WaitTime(0.5)
  MoveUnit(local1.rusifi, -1.5, 0, 1.5, true)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  SetEventMoveSpeedRate(0, 0.3)
  MoveUnit(0, -0.15, 0, 0.15, true)
  MoveCameraToUnit(0, 60)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  StartEmotion(0, 22, 96, false)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  WaitTime(0.5)
  EndEmotion(local1.rusifi)
  MoveCameraToUnit(local1.HEROINE, 60)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  StartEmotion(local1.HEROINE, 1, 96, false)
  PlaySe(54)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(14)
  WaitTime(0.5)
  WaitTime(0.5)
  EndEmotion(local1.HEROINE)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  StopBgm(120)
  WaitFrame(120)
  WaitFade()
  EndEmotion(0)
  UnloadMesData()
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.rusifi)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  PartyIn(0, 0)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera, 1)
  OnGameFlag(55)
  PlayBgm(8)
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
  OffGameFlag(4001)
end
