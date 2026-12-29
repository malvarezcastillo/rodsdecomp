Fadeout(true, true, 0, 60)
WaitFade()
PartyIn(0, 0)
do
  local local1 = {}
  local local2, local3, local4

  local function MoveCameraToUnit(unit, duration) -- lines 1009-1013
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1017-1029
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function PlacePartyNearHero() -- lines 1035-1097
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
  LoadMesData("s0041g.msg")
  DispExtraCharacter(false)
  SetUnitDir(0, 3)
  HideParty(1, true)
  HideParty(2, true)
  DeleteAllEnemy()
  local1.BOSS = LoadUnit(19, 110)
  local1.PECO = LoadUnit(19, 96)
  local1.TARO = LoadUnit(19, 94)
  local1.x, local1.y, local1.z = -10.97, 0.0078, 2.26
  SetUnitPos(local1.BOSS, local1.x + 0, local1.y, local1.z + 0)
  SetUnitPos(local1.PECO, local1.x + 0.2 + 0.15, local1.y, local1.z + 0.2 - 0.15)
  SetUnitPos(local1.TARO, local1.x + 0.2 - 0.15, local1.y, local1.z + 0.2 + 0.15)
  SetUnitPos(0, local1.x + 1, local1.y, local1.z + 1)
  RegistEnemyAnnihilationScript("/script/sub01/sub_0041h.lbn")
  SetUnitDir(local1.BOSS, 3)
  SetUnitDir(local1.PECO, 1)
  SetUnitDir(local1.TARO, 1)
  SetUnitAlpha(local1.PECO, 0, 0.01)
  SetUnitAlpha(local1.TARO, 0, 0.01)
  WaitTime(0.01)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("追放されたマジシャン", "Banished Magician　", "Banished Magician　", local1.BOSS)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  EventCameraMode()
  SetCameraPos(local1.x, local1.y, local1.z - 0.25 - 0.7)
  MoveCameraToUnit(local1.BOSS, 120)
  local1.eff = CreateEffect(local1.x - 0.4, local1.y + 0.1, local1.z - 0.4, 2, 9, true, 1.5)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  MoveCamera(20, 0.6, 0, 0.6, true)
  WaitMoveCamera()
  MoveUnit(0, local1.x + 0.8, local1.y, local1.z + 0.8)
  SetMes(1)
  WaitTime(0.5)
  StartAutoEmotion(local1.BOSS, 0, 1, 96, true)
  SetUnitDir(local1.BOSS, 1)
  MoveCameraToUnit(local1.BOSS, 15)
  WaitMoveCamera()
  WaitTime(0.5)
  DeleteEffect(local1.eff)
  SetMes(2)
  WaitTime(0.5)
  MoveCameraToUnit(0, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  MoveCameraToUnit(local1.BOSS, 15)
  WaitMoveCamera()
  WaitTime(0.1)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  StopBgm(60)
  WaitFrame(60)
  PlayBgm(27)
  SetFieldBgmNo(27)
  SetMes(6)
  WaitTime(0.5)
  MoveCamera(60, 0.2, 0, 0.2, true)
  SetMesAsync(7)
  WaitTime(0.5)
  Fadeout(true, false, 1, 1)
  WaitFade()
  PlaySe(58)
  local1.x, local1.y, local1.z = GetUnitPos(local1.TARO)
  CreateEffect(local1.x, local1.y, local1.z, 2, 24)
  CreateEffect(local1.x, local1.y + 0.05, local1.z, 2, 3)
  SetUnitAlpha(local1.TARO, 1, 0.5)
  SetUnitMotion(local1.TARO, 3)
  SetUnitFixMotionFlag(local1.TARO, false)
  Fadein(true, false, 30)
  WaitFade()
  Fadeout(true, false, 1, 1)
  WaitFade()
  PlaySe(58)
  local1.x, local1.y, local1.z = GetUnitPos(local1.PECO)
  CreateEffect(local1.x, local1.y, local1.z, 2, 24)
  CreateEffect(local1.x, local1.y + 0.05, local1.z, 2, 3)
  SetUnitAlpha(local1.PECO, 1, 0.5)
  SetUnitMotion(local1.PECO, 3)
  SetUnitFixMotionFlag(local1.PECO, false)
  Fadein(true, false, 30)
  WaitFade()
  WaitMes()
  WaitTime(0.5)
  MoveCameraToUnit(0, 15)
  WaitMoveCamera()
  WaitTime(0.1)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetMes(8)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ClearTalkInfo()
  DispExtraCharacter(true)
  HideParty(1, false)
  HideParty(2, false)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadMesData()
  PlacePartyNearHero()
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
