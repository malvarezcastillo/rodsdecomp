ChangeMap(16, 6, 0)
PlayBgm(27)
WaitFrame(20)
DeleteAllEnemy()
do
  local local1 = {}
  local local2, local3, local4

  local function PlacePartyNearHero() -- lines 1004-1035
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

  local function MoveCameraToUnit(unit, duration) -- lines 1037-1039
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1041-1047
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function TurnToUnit(unit, target) -- lines 1049-1064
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

  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  DispExtraCharacter(false)
  HideParty(1, true)
  HideParty(2, true)
  local1.NINA = LoadUnit(21, 93)
  local1.ENM = LoadUnit(19, 53)
  local1.ENM2 = LoadUnit(19, 53)
  local1.ENM3 = LoadUnit(19, 53)
  local1.ENM4 = LoadUnit(19, 53)
  SetUnitDisp(local1.ENM2, false)
  SetUnitDisp(local1.ENM3, false)
  SetUnitDisp(local1.ENM4, false)
  SetUnitAlpha(local1.ENM2, 0, 0.01)
  SetUnitAlpha(local1.ENM3, 0, 0.01)
  SetUnitAlpha(local1.ENM4, 0, 0.01)
  local1.x, local1.y, local1.z = -10.662, 0.507812, 10.345
  SetUnitPos(local1.NINA, local1.x, local1.y, local1.z)
  SetUnitPos(local1.ENM, local1.x + 0.4, local1.y, local1.z - 0.4)
  SetUnitPos(local1.ENM2, local1.x + 0.3, local1.y, local1.z - 0.6)
  SetUnitPos(local1.ENM3, local1.x + 0.7, local1.y, local1.z - 0.5)
  SetUnitPos(local1.ENM4, local1.x + 0.6, local1.y, local1.z - 0.4)
  SetUnitPos(0, -9.05, 0.507812, 9.938)
  TurnToUnit(0, local1.NINA)
  TurnToUnit(local1.NINA, 0)
  TurnToUnit(local1.ENM, local1.NINA)
  TurnToUnit(local1.ENM2, local1.NINA)
  TurnToUnit(local1.ENM3, local1.NINA)
  TurnToUnit(local1.ENM4, local1.NINA)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ニーナ ", "Nina　", "Nina　", local1.NINA)
  RegistTalkInfoL("チンピラ ", "Hoodlum　", "Hoodlum　", local1.ENM)
  SetEventMoveSpeedRate(0, 1.5)
  RegistEnemyAnnihilationScript("/script/sub03/sub_0089c.lbn")
  local1.camera = GetCameraDist()
  EventCameraMode()
  ChangeCameraDist(130, 1)
  MoveCameraBetween(local1.ENM, local1.NINA, 1)
  LoadMesData("s0089b.msg")
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  SetUnitMotion(local1.NINA, 2)
  SetUnitFixMotionFlag(local1.NINA, false)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  MoveCameraToUnit(local1.ENM, 30)
  SetBgmVolume(0, 120)
  WaitMoveCamera()
  SetUnitDisp(local1.ENM2, true)
  SetUnitAlpha(local1.ENM2, 1, 1.5)
  WaitFrame(20)
  SetUnitDisp(local1.ENM3, true)
  SetUnitAlpha(local1.ENM3, 1, 1.5)
  WaitFrame(20)
  SetUnitDisp(local1.ENM4, true)
  SetUnitAlpha(local1.ENM4, 1, 1.5)
  WaitUnitAlpha(local1.ENM4)
  StartAutoEmotion(local1.NINA, 0, 1)
  PlaySe(41)
  WaitTime(1.4)
  PlayBgm(22)
  SetFieldBgmNo(22)
  StartAutoEmotion(local1.NINA, 5, 0.8)
  PlaySe(55)
  SetUnitMotion(local1.NINA, 1)
  SetUnitFixMotionFlag(local1.NINA, false)
  WaitTime(0.8)
  SetMes(3)
  WaitTime(0.5)
  MoveCameraToUnit(0, 30)
  WaitMoveCamera()
  StartAutoEmotion(0, 0, 1)
  PlaySe(41)
  WaitTime(1)
  SetMes(4)
  WaitTime(0.5)
  CharCameraMode(0)
  MoveUnit(0, local1.x + 0.2, local1.y, local1.z - 0.1, false)
  WaitMoveUnit(0)
  TurnToUnit(0, local1.ENM)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  MoveCameraBetween(0, local1.NINA, 30)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  StartAutoEmotion(local1.ENM, 25, 1)
  PlaySe(55)
  WaitTime(1)
  SetMes(7)
  WaitTime(0.5)
  TurnToUnit(0, local1.NINA)
  SetMes(8)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  SetMes(12)
  TurnToUnit(0, local1.ENM)
  WaitTime(0.5)
  StartAutoEmotion(local1.ENM, 8, 1)
  PlaySe(41)
  WaitTime(1)
  Fadeout(true, false, 0, 60)
  WaitFade()
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  SetUnitPos(local1.ENM2, local1.x + 0.8, local1.y, local1.z - 0.6)
  SetUnitPos(local1.ENM3, local1.x + 1.2, local1.y, local1.z - 0.5)
  SetUnitPos(local1.ENM4, local1.x + 1.1, local1.y, local1.z - 0.4)
  UnloadUnit(local1.NINA)
  UnloadUnit(local1.ENM)
  UnloadMesData()
  ClearTalkInfo()
  DispExtraCharacter(true)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
