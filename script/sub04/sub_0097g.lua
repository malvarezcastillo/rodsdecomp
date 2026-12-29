Fadeout(true, true, 0, 60)
WaitFade()
DeleteAllEnemy()
do
  local local1 = {}
  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)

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

  local function MoveCameraToUnit(unit, duration) -- lines 1103-1107
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1111-1123
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1127-1133
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function TurnToUnit(unit, target) -- lines 1137-1167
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

  HideParty(1, true)
  HideParty(2, true)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  DispExtraCharacter(false)
  local1.HEROINE = LoadUnit(1, 19)
  local1.LICIRU = LoadUnit(4, 19)
  local1.ENE1 = LoadUnit(19, 47)
  local1.ENE2 = LoadUnit(19, 47)
  local1.ENE3 = LoadUnit(19, 47)
  local1.BOX = LoadUnit(20, 58)
  local1.x, local1.y, local1.z = 0.2, 0.0078, 5.25
  local1.ex, local1.ey, local1.ez = 1.74, 0.0078, 5.9
  SetUnitPos(0, local1.x + 0.8, local1.y, local1.z + 0)
  SetUnitPos(local1.HEROINE, local1.x + 0.5 + 0.05, local1.y, local1.z + 0.6)
  SetUnitPos(local1.LICIRU, local1.x + 0.7 + 0.2, local1.y, local1.z + 0.3)
  SetUnitPos(local1.ENE1, local1.ex, local1.ey, local1.ez)
  SetUnitPos(local1.ENE2, local1.ex + 0.8, local1.ey, local1.ez - 0.2)
  SetUnitPos(local1.ENE3, local1.ex + 0.8, local1.ey, local1.ez + 0.2)
  SetUnitPos(local1.BOX, local1.x, local1.y, local1.z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  SetUnitDir(0, 7)
  SetUnitDir(local1.HEROINE, 3)
  SetUnitDir(local1.LICIRU, 3)
  SetUnitDir(local1.ENE1, 3)
  SetUnitDir(local1.ENE2, 3)
  SetUnitDir(local1.ENE3, 3)
  SetUnitDir(local1.BOX, 1)
  SetEventMoveSpeedRate(local1.LICIRU, 0.4)
  EventCameraMode()
  RegistEnemyAnnihilationScript("/script/sub04/sub_0097h.lbn")
  LoadMesData("s0097g.msg")
  MoveCameraBetween(local1.LICIRU, local1.BOX, 1)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetUnitDir(local1.HEROINE, 1)
  WaitTime(0.5)
  StartAutoEmotion(local1.HEROINE, 0, 1)
  PlaySe(41)
  MoveUnit(local1.LICIRU, -0.4, 0, -0.01, true)
  WaitTime(0.5)
  x, y, z = GetUnitPos(local1.ENE1)
  MoveCamera(30, x, y, z + -0.25)
  SetMes(2)
  WaitTime(0.5)
  SetUnitMotion(local1.ENE1, 3)
  SetUnitFixMotionFlag(local1.ENE1, false)
  CreateEffect(x, y + 0.2, z + 0.1, 2, 8, false, 1.5)
  PlaySe(104)
  WaitTime(1)
  x, y, z = GetUnitPos(local1.LICIRU)
  MoveCamera(10, x, y, z + -0.25)
  TurnToUnit(0, local1.RICIRU)
  SetUnitDir(local1.HEROINE, 1)
  WaitMoveCamera()
  SetUnitDir(local1.LICIRU, 1)
  SetUnitMotion(local1.LICIRU, 7)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  ShakeCamera(10, 0.05)
  PlaySe(31)
  CreateEffect(x, y + 0.2, z + 0.1, 2, 5, false, 1)
  SetBgmVolume(0, 120)
  x, y, z = GetUnitPos(local1.LICIRU)
  local1.cnt = 5
  while local1.cnt > 0 do
    x = x - 0.03
    z = z - 0.03
    SetUnitPos(local1.LICIRU, x, y, z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetUnitMotion(local1.LICIRU, 8)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  local1.cnt = 10
  while local1.cnt > 0 do
    x = x - 0.006
    z = z - 0.006
    SetUnitPos(local1.LICIRU, x, y, z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetMes(3)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  SetUnitDir(local1.HEROINE, 1)
  MoveCameraBetween(0, local1.ENE1, 10)
  WaitMoveCamera()
  WaitTime(0.5)
  PlayBgm(22)
  SetFieldBgmNo(22)
  MoveUnit(local1.ENE1, local1.ex + 0, local1.ey, local1.ez - 0.2, false)
  MoveUnit(local1.ENE2, local1.ex + 0.1, local1.ey, local1.ez - 0.6, false)
  MoveUnit(local1.ENE3, local1.ex - 0.2, local1.ey, local1.ez + 0.2, false)
  WaitMoveUnit(local1.ENE3)
  TurnToUnit(local1.ENE2, 0)
  TurnToUnit(local1.ENE3, 0)
  WaitTime(1)
  SetMes(4)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveCamera(10, local1.x, local1.y, local1.z - 0.25 + 0.1)
  WaitMoveCamera()
  WaitTime(1)
  SetUnitMotion(local1.LICIRU, 9)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  WaitTime(0.3)
  SetUnitMotion(local1.LICIRU, 1)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.HEROINE, 2)
  SetUnitMotion(local1.LICIRU, 2)
  SetMes(6)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.BOX)
  UnloadMesData()
  ClearTalkInfo()
  DispExtraCharacter(true)
  OffGameFlag(1655)
  OffGameFlag(1656)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  HideParty(1, false)
  HideParty(2, false)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  SetUnitPos(0, local1.x, local1.y, local1.z + 0.3)
  PlacePartyNearHero()
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
