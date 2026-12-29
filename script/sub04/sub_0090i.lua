SetBgmVolume(0, 120)
Fadeout(true, true, 0, 60)
WaitFade()
DeleteAllEnemy()
do
  local local1 = {}
  local local2, local3, local4

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1001-1007
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function MoveCameraToUnit(unit, duration) -- lines 1009-1013
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function PlacePartyNearHero() -- lines 1016-1078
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

  LoadMesData("s0090i.msg")
  DispExtraCharacter(false)
  HideParty(1, true)
  HideParty(2, true)
  OnGameFlag(4000)
  local1.BOSSa = LoadUnit(19, 81)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("？？？ ", "???　", "???　", local1.BOSSa)
  SetUnitPos(local1.BOSSa, 2.9768, 0.0078, 5.4838)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSSa)
  SetUnitPos(0, local1.x - 0.3, local1.y, local1.z + 0.3)
  SetUnitDir(0, 2)
  SetUnitDir(local1.BOSSa, 0)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetEventMoveSpeedRate(0, 0.6)
  local1.camera = GetCameraDist()
  ChangeCameraDist(110, 1)
  EventCameraMode()
  MoveCameraBetween(0, local1.BOSSa, 1)
  WaitTime(0.5)
  PlayBgm(7)
  SetFieldBgmNo(7)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  MoveCameraToUnit(local1.BOSSa, 60)
  WaitMoveCamera()
  ShakeCamera(30, 0.2)
  SetUnitMotion(local1.BOSSa, 7)
  WaitFrame(30)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetUnitMotion(local1.BOSSa, 8)
  SetUnitFixMotionFlag(local1.BOSSa, false)
  WaitFrame(10)
  PlaySe(80)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSSa)
  CreateEffect(local1.x + 0.1, local1.y, local1.z - 0.1, 2, 88, false, 2)
  WaitTime(1)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetUnitAlpha(local1.BOSSa, 0, 2)
  WaitUnitAlpha(local1.BOSSa)
  SetUnitDisp(local1.BOSSa, false)
  StartAutoEmotion(0, 10, 1.5)
  WaitTime(1.5)
  SetMes(5)
  WaitTime(0.5)
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSSa)
  CreateEffect(local1.x, local1.y, local1.z, 2, 236)
  PlaySe(115)
  WaitTime(1.5)
  StartAutoEmotion(0, 0, 1)
  PlaySe(41)
  WaitTime(1)
  SetMes(6)
  WaitTime(0.5)
  MoveUnit(0, local1.x - 0.08, local1.y, local1.z + 0.08)
  WaitMoveUnit(0)
  SetMes(7)
  WaitTime(0.5)
  StartAutoEmotion(0, 10, 1.5)
  WaitTime(1.5)
  SetMes(8)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ClearTalkInfo()
  UnloadUnit(local1.BOSSa)
  DispExtraCharacter(true)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  OffGameFlag(4004)
  OffGameFlag(4001)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  OnGameFlag(1847)
  UnloadMesData()
  Fadein(true, true, 60)
  WaitFade()
end
