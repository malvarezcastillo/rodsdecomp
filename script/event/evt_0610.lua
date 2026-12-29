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

  local function MoveCameraToUnit(unit, duration) -- lines 1059-1063
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1067-1079
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.a = (local1.a + local1.aa) / 2
    local1.b = (local1.b + local1.bb) / 2
    local1.c = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveUnitBy(unit, distanceX, distanceZ, frames) -- lines 1083-1119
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

  ChangeMap(4, 1, 0)
  DispExtraCharacter(false)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  DeleteAllEnemy()
  LoadMesData("d0610.msg")
  local1.RUCIFY = LoadUnit(2, 1)
  local1.LICIRU = LoadUnit(4, 19)
  local1.NPC = LoadUnit(20, 48)
  SetUnitPos(0, -7.29, 0.0078, 1.59)
  SetUnitPos(local1.RUCIFY, -7.49, 0.0078, 2.17)
  SetUnitPos(local1.LICIRU, -7.01, 0.0078, 2.02)
  SetUnitPos(local1.NPC, -7.75, 0.0078, 0.65)
  SetUnitDir(0, 3)
  SetUnitDir(local1.RUCIFY, 3)
  SetUnitDir(local1.LICIRU, 3)
  SetUnitDir(local1.NPC, 0)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("警備員", "Security　", "Security　", local1.NPC)
  EventCameraMode()
  SetCameraPos(-8, 0.0078, 0.8)
  Fadein(true, false, 60)
  SetEventMoveSpeedRate(0, 0.5)
  SetEventMoveSpeedRate(local1.LICIRU, 0.5)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.6)
  MoveUnit(0, -8.05, 0.078, 1)
  MoveUnit(local1.RUCIFY, -8.25, 0.078, 1.2)
  MoveUnit(local1.LICIRU, -7.95, 0.078, 1.3)
  WaitTime(0.5)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.NPC)
  MoveCamera(20, local1.x - 0.1, local1.y, local1.z + -0.25 + 0.1)
  WaitMoveCamera()
  MoveUnit(local1.NPC, -0.11, 0, 0.11, true)
  WaitMoveUnit(local1.NPC)
  SetMesAsync(0)
  WaitMoveUnit(0)
  SetUnitDir(0, 2)
  WaitMoveUnit(local1.RUCIFY)
  SetUnitDir(local1.RUCIFY, 2)
  WaitMoveUnit(local1.LICIRU)
  SetUnitDir(local1.LICIRU, 2)
  WaitMes()
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  MoveCameraBetween(0, local1.NPC, 20)
  WaitMoveCamera()
  WaitTime(0.1)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  CreateEffect(local1.x + 0.07, local1.y + 0.25, local1.z - 0.1, 2, 236)
  PlaySe(115, 60)
  WaitTime(0.5)
  WaitTime(0.5)
  StartAutoEmotion(local1.NPC, 0, 1)
  PlaySe(41)
  MoveCameraToUnit(local1.NPC, 10)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  SetUnitDir(local1.LICIRU, 2)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25 - 0.1)
  WaitMoveCamera()
  WaitTime(0.1)
  SetEventMoveSpeedRate(local1.NPC, 0)
  MoveUnitBy(local1.NPC, 0.1, -0.1, 30)
  SetMes(6)
  WaitTime(0.5)
  SetEventMoveSpeedRate(0, 0.6)
  SetEventMoveSpeedRate(local1.LICIRU, 0.6)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.6)
  MoveUnit(0, -0.01, 0, -2, true)
  WaitTime(0.2)
  MoveUnit(local1.RUCIFY, 0.2, 0, -0.4, true)
  WaitTime(0.6)
  MoveUnit(local1.RUCIFY, -0.01, 0, -2, true)
  MoveUnit(local1.LICIRU, -0.1, 0, -0.4, true)
  WaitTime(0.6)
  MoveUnit(local1.LICIRU, -0.01, 0, -2, true)
  WaitTime(0.5)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = -8, 0.0078, -1.71
  MoveCamera(90, local1.x, local1.y, local1.z + -0.25)
  MoveUnit(0, local1.x, local1.y, local1.z - 0.1)
  MoveUnit(local1.RUCIFY, local1.x + 0.15, local1.y, local1.z + 0.15)
  MoveUnit(local1.LICIRU, local1.x - 0.15, local1.y, local1.z + 0.2)
  WaitMoveUnit(0)
  SetUnitDir(0, 5)
  WaitMoveUnit(local1.RUCIFY)
  SetUnitDir(local1.RUCIFY, 3)
  WaitMoveUnit(local1.LICIRU)
  SetUnitDir(local1.LICIRU, 2)
  StartEmotion(local1.RUCIFY, 22)
  WaitTime(0.5)
  SetMesAsync(7)
  WaitMes()
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  EndEmotion(local1.RUCIFY)
  MoveUnit(0, 0, 0, -1, true)
  WaitTime(0.3)
  MoveUnit(local1.RUCIFY, -0.1, 0, -1, true)
  WaitTime(0.3)
  MoveUnit(local1.LICIRU, 0.1, 0, -1, true)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitDir(local1.NPC, 3)
  local1.x, local1.y, local1.z = GetUnitPos(local1.NPC)
  MoveCamera(100, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(4001)
  ChangeMap(22, 7, 0)
  HideParty(1, true)
  HideParty(2, true)
  local1.RUCIFY = LoadUnit(2, 1)
  local1.LICIRU = LoadUnit(4, 19)
  SetUnitPos(0, 0.2, 0.0078, 9)
  SetUnitPos(local1.RUCIFY, -0.2, 0.0078, 8.75)
  SetUnitPos(local1.LICIRU, 0, 0.0078, 8.5)
  SetUnitDir(local1.RUCIFY, 0)
  SetUnitDir(local1.LICIRU, 1)
  SetUnitDir(0, 1)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  EventCameraMode()
  SetCameraPos(0, 0.0078, 6)
  MoveCamera(390, 0, 0.0078, 8.5)
  Fadein(true, false, 60)
  WaitFade()
  Set2DEffect(true, 1)
  WaitTime(4)
  Set2DEffect(true, 4)
  WaitMoveCamera()
  WaitTime(1)
  SetUnitDir(0, 3)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  SetUnitDir(local1.RUCIFY, 1)
  SetMes(11)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  HideParty(1, false)
  HideParty(2, false)
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.RUCIFY)
  UnloadMesData()
  OffGameFlag(4000)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  PlacePartyNearHero()
  OnGameFlag(21)
  DispExtraCharacter(true)
  Fadein(true, true, 60)
  WaitFade()
end
