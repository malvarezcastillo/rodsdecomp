SetBgmVolume(0, 120)
Fadeout(true, true, 0, 60)
WaitFade()
DeleteAllEnemy()
do
  local local1 = {}
  LoadMesData("s0030f.msg")

  local function PlacePartyNearHero() -- lines 1015-1077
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

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1081-1093
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function MoveCameraToUnit(unit, duration) -- lines 1097-1101
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  HideParty(1, true)
  HideParty(2, true)
  local local5 = LoadUnit(20, 28)
  local local6 = LoadUnit(20, 8)
  local local7 = LoadUnit(19, 92)
  local local8 = LoadUnit(19, 92)
  local local9 = LoadUnit(19, 92)
  OnGameFlag(4000)
  SetUnitPos(local5, -8.6155, 0.0078, -9.4331)
  SetUnitPos(local6, -8.8035, 0.0078, -9.4331)
  SetUnitPos(0, -11.0014, 0.0078, -9.0511)
  SetUnitPos(local7, -9.2734, 0.0078, -9.1511)
  SetUnitPos(local8, -9.3734, 0.0078, -9.3511)
  SetUnitPos(local9, -9.3734, 0.0078, -8.9511)
  SetUnitDir(local5, 0)
  SetUnitDir(local6, 1)
  SetUnitDir(0, 6)
  SetUnitDir(local7, 1)
  SetUnitDir(local8, 1)
  SetUnitDir(local9, 2)
  RegistTalkInfoL("マロン ", "Marlon　", "Marlon　", local5)
  RegistTalkInfoL("ジョシュア ", "Joshua　", "Joshua　", local6)
  RegistEnemyAnnihilationScript("/script/sub01/sub_0030g.lbn")
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  EventCameraMode()
  MoveCameraBetween(local7, local5, 1)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  PlayBgm(27)
  SetFieldBgmNo(27)
  WaitTime(1)
  SetMes(0)
  WaitTime(0.5)
  StartAutoEmotion(local6, 24, 1)
  PlaySe(55)
  WaitTime(1)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  MoveCameraToUnit(0, 1)
  Fadein(true, false, 60)
  WaitFrame(20)
  StartAutoEmotion(0, 0, 1)
  PlaySe(41)
  WaitTime(1.1)
  MoveCameraBetween(local7, local5, 30)
  StartEmotion(local5, 15)
  StartEmotion(local6, 15)
  WaitMoveCamera()
  WaitTime(1.5)
  MoveCameraToUnit(0, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  WaitFrame(15)
  Fadeout(true, false, 0, 60)
  WaitFade()
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadMesData()
  UnloadUnit(local5)
  UnloadUnit(local6)
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
