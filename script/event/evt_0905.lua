do
  local local1 = {}

  local function MoveCameraToUnit(unit, duration) -- lines 997-1001
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1005-1017
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1021-1027
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function PlacePartyNearHero() -- lines 1033-1095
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

  Fadeout(true, true, 0, 60)
  WaitFade()
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  OnGameFlag(4001)
  OnGameFlag(4000)
  HideParty(1, true)
  HideParty(2, true)
  local1.rusifi = LoadUnit(2, 1)
  local1.LICIRU = LoadUnit(4, 19)
  local1.DK = LoadUnit(19, 87)
  LoadMesData("d0905.msg")
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.rusifi)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  local1.x, local1.y, local1.z = 3.4, 0.0078, -3.8
  SetUnitPos(local1.DK, local1.x, local1.y, local1.z)
  SetUnitPos(0, local1.x + 0.3, local1.y, local1.z + 0.3)
  SetUnitPos(local1.rusifi, local1.x + 1.2, local1.y, local1.z + 0.7)
  SetUnitPos(local1.LICIRU, local1.x + 0.9, local1.y, local1.z + 1)
  SetUnitDir(local1.DK, 1)
  SetUnitDir(0, 3)
  SetUnitDir(local1.rusifi, 3)
  SetUnitDir(local1.LICIRU, 3)
  PlayBgm(28)
  EventCameraMode()
  MoveCameraBetween(0, local1.DK, 1)
  WaitMoveCamera()
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetEventMoveSpeedRate(0, 1.3)
  SetEventMoveSpeedRate(local1.rusifi, 0.6)
  SetEventMoveSpeedRate(local1.LICIRU, 0.6)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  MoveCamera(10, -0.15, 0, -0.35, true)
  SetUnitMotion(0, 3)
  WaitUnitMotion(0)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  ShakeCamera(10, 0.5)
  Fadeout(true, false, 1, 1)
  WaitFade()
  local1.x, local1.y, local1.z = GetUnitPos(0)
  CreateEffect(local1.x - 0.15, local1.y + 0.3, local1.z - 0.07, 2, 200, false, 1)
  CreateEffect(local1.x - 0.15, local1.y + 0.3, local1.z - 0.07, 2, 6, false, 1)
  PlaySe(72)
  Fadein(true, false, 3)
  WaitFade()
  WaitTime(0.5)
  WaitTime(0.5)
  StopBgm(180)
  WaitTime(0.5)
  ShakeCamera(10, 0.5)
  Fadeout(true, false, 1, 1)
  WaitFade()
  local1.x, local1.y, local1.z = GetUnitPos(local1.DK)
  CreateEffect(local1.x + 0.07, local1.y - 0.1 + 0.2, local1.z + 0.15, 2, 175, false, 1)
  PlaySe(396)
  Fadein(true, false, 3)
  WaitFade()
  WaitTime(0.5)
  WaitTime(0.5)
  ShakeCamera(10, 0.5)
  Fadeout(true, false, 1, 1)
  WaitFade()
  local1.x, local1.y, local1.z = GetUnitPos(local1.DK)
  CreateEffect(local1.x - 0.07, local1.y - 0.15 + 0.2, local1.z + 0.25, 2, 175, false, 1)
  PlaySe(396, 64)
  Fadein(true, false, 3)
  WaitFade()
  WaitTime(0.2)
  ShakeCamera(10, 0.5)
  Fadeout(true, false, 1, 1)
  WaitFade()
  local1.x, local1.y, local1.z = GetUnitPos(local1.DK)
  CreateEffect(local1.x - 0.05, local1.y - 0 + 0.2, local1.z + 0.1, 2, 175, false, 1.5)
  PlaySe(396)
  Fadein(true, false, 3)
  WaitFade()
  WaitTime(0.5)
  WaitTime(0.5)
  ShakeCamera(-1, 0.1)
  CreateEffect(local1.x, local1.y, local1.z + 0.1, 2, 176, false, 2)
  WaitTime(0.5)
  PlaySe(395)
  Fadeout(true, false, 1, 60)
  WaitFade()
  MoveCamera(1, 0, 0, 0.2, true)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.DK)
  UnloadUnit(local1.DK)
  local1.DK = LoadUnit(21, 16, 18, 1)
  RegistTalkInfoL("親父", "Father　", "Father　", local1.DK, 70, -550)
  SetUnitPos(local1.DK, local1.x, local1.y, local1.z)
  SetUnitDir(local1.DK, 1)
  SetUnitMotion(local1.DK, 8)
  SetUnitFixMotionFlag(local1.DK, false)
  ShakeCamera(-1, 0.05)
  CreateEffect(local1.x, local1.y, local1.z + 0.1, 2, 176, false, 2)
  PlaySe(394)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(0.5)
  WaitTime(0.5)
  ShakeCamera(0, 0)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.DK)
  MoveCamera(100, local1.x - 0.07, local1.y, local1.z - 0.1 + -0.25)
  WaitTime(0.5)
  MoveUnit(0, local1.x, local1.y, local1.z - 0.25)
  WaitMoveUnit(0)
  SetUnitDir(0, 0)
  WaitTime(0.3)
  MoveUnit(local1.LICIRU, local1.x + 0.15, local1.y, local1.z + 0.4)
  WaitTime(0.2)
  MoveUnit(local1.rusifi, local1.x + 0.35, local1.y, local1.z + 0.2)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  MoveCameraToUnit(0, 5)
  WaitMoveCamera()
  WaitTime(0.1)
  StartAutoEmotion(0, 0, 1, 96, true)
  SetMes(3)
  WaitTime(0.5)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.DK)
  MoveCamera(60, local1.x - 0.15, local1.y, local1.z - 0.05 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  PlayBgm(14)
  local1.gx, local1.gy, local1.gz = local1.x - 0.07, local1.y, local1.z - 0.1
  SetMes(16)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  MoveCameraToUnit(0, 10)
  WaitMoveCamera()
  WaitTime(0.1)
  StartAutoEmotion(0, 0, 1, 96, true)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.DK)
  MoveCamera(150, local1.x - 0.15, local1.y, local1.z - 0.05 + -0.25)
  WaitTime(0.5)
  SetUnitAlpha(local1.DK, 0, 1)
  WaitTime(1)
  local1.x, local1.y, local1.z = GetUnitPos(local1.DK)
  UnloadUnit(local1.DK)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  local1.eff = CreateEffect(local1.x - 0.15, local1.y + 0.05, local1.z - 0.1, 2, 235)
  PlaySe(62)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  PlaySe(4, 127)
  SetMes(15)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCameraToUnit(0, 100)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  ClearTalkInfo()
  SetUnitMotion(0, 7)
  SetUnitFixMotionFlag(0, false)
  local1.x, local1.y, local1.z = GetCameraPos()
  local1.cnt = 0
  while local1.cnt < 20 do
    local1.z = local1.z - local1.cnt / 300
    SetCameraPos(local1.x, local1.y, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt + 1
  end
  SetMesAsync(14)
  local1.x, local1.y, local1.z = GetCameraPos()
  local1.cnt = 20
  while 60 > local1.cnt do
    local1.z = local1.z - local1.cnt / 300
    SetCameraPos(local1.x, local1.y, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt + 1
  end
  WaitMes()
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  StopBgm(180)
  WaitFrame(210)
  WaitFade()
  AddItem(22, 36, 1)
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.rusifi)
  UnloadMesData()
  CharCameraMode(0)
  ChangeCameraDist(local1.camera, 1)
  WaitFrame(1)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  AddGuildFame(350)
  OffGameFlag(4004)
  OffGameFlag(4001)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  ChangeScript("/script/event/evt_0906.lbn")
  return
end
