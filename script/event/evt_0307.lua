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

  local function PlacePartyNearHero() -- lines 1011-1042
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

  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  local1.camera = GetCameraDist()
  HideParty(0, false)
  local1.HEROINE = SearchUnitID(1)
  local1.rusifi = SearchUnitID(2)
  local1.BOSS = SearchUnitID(19, 82)
  SetEventMoveSpeedRate(local1.BOSS, 0.5)
  LoadMesData("d0307.msg")
  MoveCameraToUnit(0, 1)
  WaitFrame(1)
  SetEventMoveSpeedRate(0, 1.3)
  SetEventMoveSpeedRate(local1.HEROINE, 0.8)
  SetEventMoveSpeedRate(local1.rusifi, 1.3)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  ChangeCameraDist(120, 1)
  WaitCameraDist()
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSS)
  SetCameraPos(local1.x + 0.5, local1.y, local1.z + -0.25 - 0.5)
  MoveCamera(170, local1.x + 0, local1.y, local1.z + -0.25 - 0)
  Fadein(true, false, 30)
  WaitFade()
  SetUnitMotion(local1.HEROINE, 2)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  ClearTalkInfo()
  WaitTime(0.5)
  SetUnitDir(local1.BOSS, 2)
  WaitTime(0.5)
  SetMesAsync(8)
  WaitTime(0.5)
  PlaySe(73)
  SetUnitMotion(local1.BOSS, 3)
  SetUnitFixMotionFlag(local1.BOSS, false)
  WaitMes()
  WaitTime(0.5)
  StartEmotion(local1.rusifi, 15, 96, false)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  WaitMoveCamera()
  Fadeout(true, false, 0, 30)
  WaitFade()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  local1.x, local1.y, local1.z = GetUnitPos(0)
  SetCameraPos(local1.x - 0.3, local1.y, local1.z + -0.25 + 0.3)
  Fadein(true, false, 30)
  MoveCameraBetween(0, local1.rusifi, 20)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.rusifi, 0)
  SetUnitMotion(local1.rusifi, 0)
  SetUnitFixMotionFlag(local1.rusifi, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.rusifi)
  local1.cnt = 30
  while local1.cnt > 0 do
    local1.x = local1.x + 0.002
    local1.z = local1.z - 0.002
    SetUnitPos(local1.rusifi, local1.x, local1.y, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetUnitMotion(local1.rusifi, 1)
  SetUnitFixMotionFlag(local1.rusifi, false)
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitMotion(local1.rusifi, 0)
  SetUnitFixMotionFlag(local1.rusifi, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.rusifi)
  local1.cnt = 15
  while local1.cnt > 0 do
    local1.x = local1.x + 0.002
    local1.z = local1.z - 0.002
    SetUnitPos(local1.rusifi, local1.x, local1.y, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetUnitMotion(local1.rusifi, 1)
  SetUnitFixMotionFlag(local1.rusifi, false)
  WaitTime(0.5)
  WaitTime(0.5)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.rusifi)
  SetUnitDir(0, 2)
  SetMes(10)
  WaitTime(0.5)
  MoveCameraToUnit(local1.rusifi, 20)
  WaitMoveCamera()
  CharCameraMode(local1.rusifi)
  WaitTime(0.1)
  EndEmotion(local1.rusifi)
  WaitTime(0.5)
  StartEmotion(local1.rusifi, 10, 96, false)
  WaitTime(1.5)
  EndEmotion(local1.rusifi)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.rusifi, 1.3)
  MoveUnit(local1.rusifi, -0.5, 0, 0.9, true)
  WaitTime(0.5)
  SetUnitDir(0, 0)
  WaitMoveUnit(local1.rusifi)
  SetUnitMotion(local1.rusifi, 7)
  SetUnitFixMotionFlag(local1.rusifi, false)
  WaitTime(0.2)
  SetUnitMotion(local1.rusifi, 2)
  SetUnitFixMotionFlag(local1.rusifi, false)
  WaitTime(0.5)
  SetMesAsync(11)
  WaitMes()
  WaitTime(0.5)
  ClearTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　")
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.rusifi, 83, 350)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSS)
  MoveUnit(local1.rusifi, local1.x + 0.3, local1.y, local1.z - 0.3)
  WaitTime(0.5)
  MoveUnit(0, -0.3, 0, 0.65, true)
  MoveUnit(local1.HEROINE, -0.1, 0, 1, true)
  WaitMoveUnit(local1.rusifi)
  SetUnitMotion(local1.rusifi, 2)
  SetUnitFixMotionFlag(local1.rusifi, false)
  SetUnitMotion(local1.rusifi, 3)
  SetUnitFixMotionFlag(local1.rusifi, false)
  WaitTime(0.3)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  PlaySe(73)
  SetUnitMotion(local1.BOSS, 3)
  SetUnitFixMotionFlag(local1.BOSS, false)
  StartAutoEmotion(local1.rusifi, 0, 0.7, 96, false)
  SetUnitMotion(local1.rusifi, 1)
  SetUnitFixMotionFlag(local1.rusifi, false)
  WaitTime(0.3)
  MoveUnit(local1.rusifi, 0.2, 0, -0.2, true)
  WaitMoveUnit(local1.rusifi)
  SetUnitDir(local1.rusifi, 0)
  SetEventMoveSpeedRate(local1.BOSS, 0.3)
  MoveUnit(local1.BOSS, 0.3, 0, -0.3, true)
  WaitTime(0.5)
  StartEmotion(local1.rusifi, 15, 96, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.rusifi)
  local1.cnt = 60
  while local1.cnt > 0 do
    local1.x = local1.x + 0.002
    local1.z = local1.z - 0.002
    SetUnitPos(local1.rusifi, local1.x, local1.y, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  EndEmotion(local1.rusifi)
  WaitMoveUnit(local1.BOSS)
  PlaySe(73)
  SetUnitMotion(local1.BOSS, 3)
  SetUnitFixMotionFlag(local1.BOSS, false)
  WaitTime(0.5)
  SetUnitMotion(local1.rusifi, 7)
  SetUnitFixMotionFlag(local1.rusifi, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.rusifi)
  local1.cnt = 20
  while local1.cnt > 0 do
    local1.x = local1.x + 0.004
    local1.z = local1.z - 0.004
    SetUnitPos(local1.rusifi, local1.x, local1.y, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetUnitMotion(local1.rusifi, 9)
  SetUnitFixMotionFlag(local1.rusifi, false)
  WaitTime(0.5)
  WaitTime(0.5)
  StartAutoEmotion(local1.rusifi, 0, 1, 70, true)
  MoveUnit(local1.BOSS, 0.2, 0, -0.2, true)
  WaitTime(0.3)
  SetCameraToUnit(local1.rusifi)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  MoveCameraToUnit(0, 10)
  WaitMoveCamera()
  WaitTime(0.1)
  StopBgm(120)
  StartEmotion(local1.HEROINE, 0, 96, true)
  StartEmotion(0, 0, 96, true)
  SetMes(0)
  WaitTime(0.5)
  EndEmotion(local1.HEROINE)
  EndEmotion(0)
  MoveCameraToUnit(local1.rusifi, 10)
  WaitMoveCamera()
  WaitTime(0.1)
  PlaySe(73)
  SetUnitMotion(local1.BOSS, 3)
  SetUnitFixMotionFlag(local1.BOSS, false)
  WaitTime(0.5)
  Fadeout(true, false, 1, 1)
  WaitFade()
  Fadein(true, false, 10)
  MoveCamera(20, 0.55, 0, -0.5, true)
  PlaySe(72)
  local1.x, local1.y, local1.z = GetUnitPos(local1.rusifi)
  CreateEffect(local1.x, local1.y + 0.3, local1.z, 2, 6)
  WaitFrame(3)
  CreateEffect(local1.x - 0.05, local1.y + 0.3, local1.z + 0.02, 2, 6)
  WaitFrame(3)
  CreateEffect(local1.x + 0.02, local1.y + 0.3, local1.z + 0.05, 2, 6)
  SetMesAsync(1)
  SetUnitMotion(local1.rusifi, 7)
  SetUnitFixMotionFlag(local1.rusifi, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.rusifi)
  local1.cnt = 10
  while local1.cnt > 0 do
    local1.x = local1.x + 0.04
    local1.z = local1.z - 0.05
    SetUnitPos(local1.rusifi, local1.x, local1.y, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetUnitMotion(local1.rusifi, 8)
  SetUnitFixMotionFlag(local1.rusifi, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.rusifi)
  local1.cnt = 10
  while local1.cnt > 0 do
    local1.x = local1.x + 0.008
    local1.z = local1.z - 0.01
    SetUnitPos(local1.rusifi, local1.x, local1.y, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetUnitDir(local1.HEROINE, 2)
  SetUnitDir(0, 6)
  WaitMes()
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.rusifi)
  local1.eff = CreateEffect(local1.x + 0.15, local1.y, local1.z, 2, 30)
  MoveCamera(45, -0.1, 0, 0, true)
  local1.x, local1.y, local1.z = GetUnitPos(local1.rusifi)
  SetEventMoveSpeedRate(local1.HEROINE, 1)
  MoveUnit(0, local1.x - 0.2, local1.y, local1.z - 0.17)
  MoveUnit(local1.HEROINE, local1.x + 0.25, local1.y, local1.z + 0.2)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSS)
  SetUnitPos(local1.BOSS, local1.x - 0.1, local1.y, local1.z + 0.1)
  PlayBgm(22)
  SetMesAsync(2)
  WaitMoveUnit(local1.HEROINE)
  SetUnitDir(local1.HEROINE, 3)
  SetUnitMotion(local1.HEROINE, 2)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  WaitMoveUnit(0)
  SetUnitDir(0, 1)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  WaitMes()
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSS)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25 - 0)
  WaitMoveCamera()
  WaitTime(0.5)
  PlaySe(92)
  SetUnitMotion(local1.BOSS, 3)
  SetUnitFixMotionFlag(local1.BOSS, false)
  SetUnitDir(local1.BOSS, 1)
  WaitTime(0.1)
  SetUnitDir(local1.BOSS, 0)
  WaitTime(0.1)
  SetUnitDir(local1.BOSS, 3)
  WaitTime(0.1)
  SetUnitDir(local1.BOSS, 2)
  WaitTime(0.2)
  Fadeout(true, false, 1, 1)
  WaitFade()
  ShakeCamera(30, 0.5)
  Fadein(true, false, 10)
  PlaySe(73)
  CreateEffect(local1.x, local1.y, local1.z, 2, 88)
  WaitTime(0.5)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveCamera(10, local1.x + 0.15, local1.y, local1.z + -0.25 + 0.35)
  WaitMoveCamera()
  SetUnitDir(0, 0)
  SetUnitDir(local1.HEROINE, 0)
  WaitTime(0.5)
  MoveUnit(0, -0.01, 0, 0.2, true)
  MoveUnit(local1.HEROINE, -0.2, 0, 0, true)
  WaitMoveUnit(0)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  WaitMoveUnit(local1.HEROINE)
  SetUnitMotion(local1.HEROINE, 2)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  StartEmotion(local1.HEROINE, 15, 96, false)
  WaitTime(1)
  WaitTime(0.5)
  local1.VISERUK = LoadUnit(3, 5)
  SetUnitPos(local1.VISERUK, -4.9, 0.0078, 4.5)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  StopBgm(60)
  EndEmotion(local1.HEROINE)
  MoveCamera(60, -5.1000000000000005, 0.0078, 4.45)
  WaitMoveCamera()
  WaitTime(0.5)
  PlayBgm(27)
  SetMesAsync(4)
  WaitMoveUnit(local1.VISERUK)
  WaitMes()
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSS)
  SetUnitPos(local1.BOSS, local1.x - 0.1, local1.y, local1.z + 0.1)
  SetUnitDir(0, 2)
  SetUnitDir(local1.HEROINE, 2)
  WaitMoveCamera()
  WaitTime(0.5)
  MoveCameraToUnit(0, 20)
  WaitMoveCamera()
  WaitTime(0.1)
  StartEmotion(0, 0, 96, true)
  SetMes(5)
  WaitTime(0.5)
  EndEmotion(0)
  MoveCamera(60, 0, 0, -0.3, true)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  SetEventMoveSpeedRate(local1.VISERUK, 1.2)
  MoveUnit(local1.VISERUK, local1.x + 0.1, local1.y, local1.z - 0.6)
  WaitTime(0.5)
  SetUnitDir(local1.HEROINE, 3)
  SetMesAsync(6)
  WaitMoveUnit(local1.VISERUK)
  SetUnitMotion(local1.VISERUK, 2)
  SetUnitFixMotionFlag(local1.VISERUK, false)
  WaitMes()
  WaitTime(0.5)
  MoveCameraToUnit(0, 10)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitDir(0, 0)
  SetUnitDir(local1.HEROINE, 0)
  SetMes(7)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  DeleteEffect(local1.eff)
  UnloadMesData()
  ClearTalkInfo()
  UnloadUnit(local1.rusifi)
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.VISERUK)
  PartyIn(0, 0)
  CharCameraMode(0)
  PartyOut(1)
  PartyOut(2)
  PartyIn(1, 1)
  PartyIn(2, 3)
  UnitStatusRefresh(2)
  PartyOut(2)
  PartyIn(2, 3)
  if GetBaseLevel(2) < 25 then
    LevelUp(2, 24, 0)
    LevelUp(2, 14, 1)
  end
  SetUnitDisp(3, true)
  SetUnitDir(0, 0)
  PlacePartyNearHero()
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  SetFieldBgmNo(27)
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
