Fadeout(true, true, 0, 30)
WaitFade()
do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 1005-1061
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

  local function MoveCameraToUnit(unit, duration) -- lines 1067-1071
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1075-1087
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.a = (local1.a + local1.aa) / 2
    local1.b = (local1.b + local1.bb) / 2
    local1.c = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1091-1097
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function JumpUnit(unit, height) -- lines 1101-1123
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

  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  HideParty(1, true)
  HideParty(2, true)
  OnGameFlag(4000)
  local1.BOSS1 = LoadUnit(19, 67)
  local1.RUCIFY = LoadUnit(2, 1, 1)
  local1.LICIRU = LoadUnit(4, 19, 1)
  LoadMesData("d0611.msg")
  OnGameFlag(4004)
  local1.x, local1.y, local1.z = 4.3, 0.0078, -4
  SetUnitPos(0, local1.x + 0 + 0.7, local1.y, local1.z + 0 + 0.7)
  SetUnitPos(local1.RUCIFY, local1.x + 0.25 + 0.7, local1.y, local1.z + 0.4 + 0.7)
  SetUnitPos(local1.LICIRU, local1.x + 0.4 + 0.7, local1.y, local1.z + 0.15 + 0.7)
  SetUnitPos(local1.BOSS1, local1.x - 0.9, local1.y, local1.z - 0.9)
  SetUnitDir(0, 3)
  SetUnitDir(local1.RUCIFY, 3)
  SetUnitDir(local1.LICIRU, 3)
  SetUnitDir(local1.BOSS1, 1)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  EventCameraMode()
  SetCameraPos(local1.x, local1.y, local1.z + -0.25)
  SetEventMoveSpeedRate(local1.BOSS1, 0.4)
  SetEventMoveSpeedRate(0, 0.7)
  SetEventMoveSpeedRate(local1.LICIRU, 0.7)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.7)
  Fadein(true, false, 30)
  WaitFade()
  MoveUnit(0, local1.x + 0, local1.y, local1.z + 0)
  WaitTime(0.5)
  MoveUnit(local1.RUCIFY, local1.x + 0.25, local1.y, local1.z + 0.4)
  MoveUnit(local1.LICIRU, local1.x + 0.4, local1.y, local1.z + 0.15)
  WaitMoveUnit(0)
  StartAutoEmotion(0, 0, 1, 96, true)
  WaitTime(1)
  MoveCameraToUnit(local1.BOSS1, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  CharCameraMode(local1.BOSS1)
  MoveUnit(local1.BOSS1, 0.11, 0, 0.11, true)
  WaitMoveUnit(local1.BOSS1)
  PlaySe(89)
  ShakeCamera(10, 0.2)
  WaitTime(0.5)
  MoveUnit(local1.BOSS1, 0.11, 0, 0.11, true)
  WaitMoveUnit(local1.BOSS1)
  PlaySe(89)
  ShakeCamera(10, 0.2)
  WaitTime(0.5)
  MoveUnit(local1.BOSS1, 0.11, 0, 0.11, true)
  WaitMoveUnit(local1.BOSS1)
  PlaySe(89)
  ShakeCamera(10, 0.2)
  WaitTime(0.5)
  MoveUnit(local1.BOSS1, 0.11, 0, 0.11, true)
  WaitMoveUnit(local1.BOSS1)
  PlaySe(89)
  ShakeCamera(10, 0.2)
  WaitTime(0.5)
  SetCameraToUnit(local1.BOSS1)
  local1.BOSS2 = LoadUnit(19, 67)
  SetUnitPos(local1.BOSS2, local1.x + 1.2, local1.y, local1.z + 1.2)
  SetEventMoveSpeedRate(local1.BOSS2, 0.4)
  SetUnitDir(local1.BOSS2, 3)
  RegistEnemyAnnihilationScript("/script/event/evt_0612.lbn")
  local1.NPC = LoadUnit(20, 48)
  SetUnitPos(local1.NPC, local1.x + 1.2, local1.y, local1.z + 1.2 + 0.5)
  SetUnitDir(local1.NPC, 3)
  SetEventMoveSpeedRate(local1.NPC, 0.5)
  RegistTalkInfoL("隊長", "Captain　", "Captain　", local1.NPC)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveCamera(30, local1.x + 0.6, local1.y, local1.z + -0.25 + 0.6)
  WaitMoveCamera()
  WaitTime(0.1)
  SetUnitDir(local1.RUCIFY, 1)
  WaitTime(0.5)
  StartAutoEmotion(local1.RUCIFY, 0, 1, 96, true)
  WaitTime(0.5)
  MoveUnit(local1.BOSS2, -0.11, 0, -0.11, true)
  WaitMoveUnit(local1.BOSS2)
  PlaySe(89)
  ShakeCamera(10, 0.2)
  SetUnitDir(local1.LICIRU, 1)
  WaitTime(0.5)
  MoveUnit(local1.BOSS2, -0.11, 0, -0.11, true)
  WaitMoveUnit(local1.BOSS2)
  PlaySe(89)
  ShakeCamera(10, 0.2)
  WaitTime(0.5)
  MoveUnit(local1.BOSS2, -0.11, 0, -0.11, true)
  WaitMoveUnit(local1.BOSS2)
  PlaySe(89)
  ShakeCamera(10, 0.2)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveCamera(30, local1.x + 0.2, local1.y, local1.z + -0.25 + 0.2)
  MoveCameraBetween(local1.LICIRU, 0, 20)
  WaitMoveCamera()
  WaitTime(0.1)
  StartEmotion(local1.LICIRU, 15)
  SetMesAsync(0)
  SetEventMoveSpeedRate(0, 0)
  SetEventMoveSpeedRate(local1.LICIRU, 0)
  SetEventMoveSpeedRate(local1.RUCIFY, 0)
  SetUnitMotion(0, 0)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.RUCIFY, 0)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  SetUnitMotion(local1.LICIRU, 0)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  local1.cnt = 30
  while local1.cnt > 0 do
    local1.x, local1.y, local1.z = GetUnitPos(local1.RUCIFY)
    local1.x = local1.x - 0.0016666666666666668
    local1.z = local1.z - 0.0016666666666666668
    SetUnitPos(local1.RUCIFY, local1.x, local1.y, local1.z)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.x = local1.x + 0.0016666666666666668
    local1.z = local1.z + 0.0016666666666666668
    SetUnitPos(0, local1.x, local1.y, local1.z)
    local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
    local1.x = local1.x - 0.0016666666666666668
    local1.z = local1.z - 0.0016666666666666668
    SetUnitPos(local1.LICIRU, local1.x, local1.y, local1.z)
    Pass()
    local1.cnt = local1.cnt - 1
  end
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.RUCIFY, 1)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  SetUnitMotion(local1.LICIRU, 1)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  MoveUnit(local1.BOSS1, 0.11, 0, 0.11, true)
  MoveUnit(local1.BOSS2, -0.11, 0, -0.11, true)
  WaitMoveUnit(local1.BOSS2)
  PlaySe(89)
  ShakeCamera(10, 0.2)
  WaitTime(0.5)
  MoveUnit(local1.BOSS1, 0.11, 0, 0.11, true)
  MoveUnit(local1.BOSS2, -0.11, 0, -0.11, true)
  WaitMoveUnit(local1.BOSS2)
  PlaySe(89)
  ShakeCamera(10, 0.2)
  WaitMes()
  WaitTime(0.5)
  EndEmotion(local1.LICIRU)
  SetUnitDisp(local1.NPC, true)
  MoveCameraToUnit(local1.NPC, 60)
  SetMes(1)
  WaitTime(0.5)
  StopBgm(120)
  SetMes(2)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  MoveCameraBetween(local1.RUCIFY, local1.LICIRU, 30)
  WaitMoveCamera()
  WaitTime(0.1)
  StartAutoEmotion(0, 0, 1)
  StartAutoEmotion(local1.LICIRU, 0, 1)
  StartAutoEmotion(local1.RUCIFY, 0, 1)
  PlaySe(41)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  PlayBgm(22)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSS2)
  MoveCamera(60, local1.x - 0.15, local1.y, local1.z + 0.05 + -0.25 + 0.3)
  MoveUnit(local1.NPC, local1.x - 0.2, local1.y, local1.z + 0.3)
  WaitMoveUnit(local1.NPC)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  MoveCameraToUnit(local1.LICIRU, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  MoveCameraToUnit(local1.RUCIFY, 30)
  SetMes(8)
  WaitTime(0.5)
  WaitTime(0.5)
  StartAutoEmotion(local1.RUCIFY, 0, 1)
  PlaySe(41)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  MoveCameraBetween(local1.RUCIFY, local1.LICIRU, 30)
  SetUnitDir(local1.LICIRU, 0)
  SetMes(11)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  SetUnitDir(local1.RUCIFY, 2)
  SetMes(13)
  WaitTime(0.5)
  StartAutoEmotion(local1.LICIRU, 1, 1)
  PlaySe(54)
  SetMes(14)
  WaitTime(0.5)
  StartAutoEmotion(local1.RUCIFY, 11, 1.5)
  PlaySe(52)
  WaitTime(0.5)
  SetMes(15)
  WaitTime(0.5)
  JumpUnit(local1.LICIRU, 0.5)
  SetMes(16)
  WaitTime(0.5)
  StartAutoEmotion(local1.RUCIFY, 7, 1)
  PlaySe(41)
  JumpUnit(local1.RUCIFY, 0.3)
  WaitTime(0.5)
  StartAutoEmotion(local1.LICIRU, 7, 1)
  PlaySe(41)
  JumpUnit(local1.LICIRU, 0.3)
  WaitTime(0.5)
  StartAutoEmotion(local1.RUCIFY, 7, 1)
  PlaySe(41)
  JumpUnit(local1.RUCIFY, 0.3)
  WaitTime(0.5)
  MoveCameraToUnit(local1.NPC, 45)
  WaitMoveCamera()
  WaitTime(0.5)
  StartEmotion(local1.NPC, 10)
  WaitTime(1.5)
  EndEmotion(local1.NPC)
  WaitTime(0.5)
  SetMes(17)
  WaitTime(0.5)
  MoveCameraBetween(local1.LICIRU, local1.RUCIFY, 10)
  WaitMoveCamera()
  WaitTime(0.1)
  SetUnitDir(local1.LICIRU, 1)
  SetUnitDir(local1.RUCIFY, 1)
  StartEmotion(local1.LICIRU, 7, 96, true)
  StartEmotion(local1.RUCIFY, 7)
  SetMes(18)
  WaitTime(0.5)
  WaitTime(0.2)
  EndEmotion(local1.RUCIFY)
  EndEmotion(local1.LICIRU)
  MoveCameraToUnit(local1.NPC, 60)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(19)
  WaitTime(0.5)
  SetMes(20)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSS1)
  MoveCamera(20, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  StartAutoEmotion(local1.BOSS1, 23, 1)
  PlaySe(53)
  WaitTime(0.4)
  PlaySe(249)
  WaitTime(0.2)
  CreateEffect(local1.x + 0.3, local1.y, local1.z + 0.3, 2, 89, false, 2)
  SetUnitMotion(local1.BOSS1, 3)
  SetUnitFixMotionFlag(local1.BOSS1, false)
  WaitTime(0.3)
  CreateEffect(local1.x + 0.3, local1.y, local1.z + 0.3, 2, 88, false, 2)
  WaitTime(0.2)
  ShakeCamera(45, 1)
  WaitTime(0.2)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSS2)
  MoveCamera(10, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  PlaySe(249)
  WaitTime(0.2)
  CreateEffect(local1.x - 0.3, local1.y, local1.z - 0.1, 2, 89, false, 2)
  SetUnitMotion(local1.BOSS2, 3)
  SetUnitFixMotionFlag(local1.BOSS2, false)
  WaitTime(0.3)
  CreateEffect(local1.x - 0.3, local1.y, local1.z, 2, 88, false, 2)
  WaitTime(0.2)
  ShakeCamera(45, 1)
  WaitTime(0.8)
  MoveCameraToUnit(0, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMesAsync(21)
  WaitTime(0.5)
  SetUnitDir(0, 3)
  SetUnitMotion(0, 7)
  SetUnitFixMotionFlag(0, false)
  WaitTime(0.2)
  Fadeout(true, false, 0, 1)
  WaitFade()
  Fadeout(true, false, 1, 1)
  WaitFade()
  ShakeCamera(30, 0.5)
  PlaySe(105)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  Fadein(true, false, 10)
  WaitMes()
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveCamera(60, local1.x + 0.15, local1.y, local1.z + -0.25 + 0.15)
  SetMes(22)
  WaitTime(0.5)
  SetMes(23)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  StopBgm(60)
  WaitFrame(90)
  WaitFade()
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.NPC)
  HideParty(1, false)
  HideParty(2, false)
  UnloadMesData()
  PartyIn(0, 0)
  PlacePartyNearHero()
  CharCameraMode(0)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  OnGameFlag(22)
  OffGameFlag(315)
  PlayBgm(27)
  SetFieldBgmNo(27)
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
