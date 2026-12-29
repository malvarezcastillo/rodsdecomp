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
  local1.RUCIFY = LoadUnit(2, 19)
  local1.HEROINE = LoadUnit(1, 19)
  local1.ENE1 = LoadUnit(19, 74)
  local1.ENE2 = LoadUnit(19, 92)
  local1.ENE3 = LoadUnit(19, 92)
  local1.x, local1.y, local1.z = 9.5, 0.0078, 4.7
  local1.ex, local1.ey, local1.ez = 8.5, 0.0078, 2.6999999999999997
  SetUnitPos(local1.RUCIFY, local1.x, local1.y, local1.z)
  SetUnitPos(0, local1.x - 0.2, local1.y, local1.z + 0.2)
  SetUnitPos(local1.HEROINE, local1.x + 0.2, local1.y, local1.z - 0.2)
  SetUnitPos(local1.ENE1, local1.ex + 0.2, local1.ey, local1.ez + 0.2)
  SetUnitPos(local1.ENE2, local1.ex + 0.2 - 0.2, local1.ey, local1.ez + 0.2 + 0.6)
  SetUnitPos(local1.ENE3, local1.ex + 0.2 + 0.4, local1.ey, local1.ez + 0.2 + 0.3)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  SetUnitDir(0, 3)
  SetUnitDir(local1.RUCIFY, 3)
  SetUnitDir(local1.HEROINE, 3)
  SetUnitDir(local1.ENE1, 1)
  SetUnitDir(local1.ENE2, 1)
  SetUnitDir(local1.ENE3, 1)
  EventCameraMode()
  RegistEnemyAnnihilationScript("/script/sub04/sub_0096i.lbn")
  LoadMesData("s0096g.msg")
  MoveCameraBetween(0, local1.HEROINE, 1)
  SetBgmVolume(0, 120)
  Fadein(true, false, 60)
  WaitFade()
  StartAutoEmotion(0, 0, 1)
  StartAutoEmotion(local1.RUCIFY, 0, 1)
  StartAutoEmotion(local1.HEROINE, 0, 1)
  PlaySe(41)
  WaitTime(1)
  local1.x, local1.y, local1.z = GetUnitPos(local1.ENE1)
  MoveCamera(30, local1.x + 0.1, local1.y, local1.z - 0.25 + 0.2)
  WaitMoveCamera()
  WaitTime(2)
  x, y, z = GetUnitPos(local1.RUCIFY)
  MoveCamera(30, x, y, z + -0.25)
  WaitMoveCamera()
  WaitTime(1)
  PlayBgm(27)
  SetFieldBgmNo(27)
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  TurnToUnit(local1.RUCIFY, local1.HEROINE)
  SetMes(2)
  WaitTime(0.5)
  SetUnitMotion(local1.HEROINE, 2)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  SetMes(3)
  WaitTime(0.5)
  TurnToUnit(local1.RUCIFY, 0)
  SetUnitMotion(local1.RUCIFY, 2)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  SetMes(4)
  WaitTime(0.5)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetMes(5)
  WaitTime(0.5)
  TurnToUnit(local1.RUCIFY, local1.ENE1)
  SetMes(6)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.HEROINE)
  UnloadMesData()
  ClearTalkInfo()
  DispExtraCharacter(true)
  OffGameFlag(1647)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
