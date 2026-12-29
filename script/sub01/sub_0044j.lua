Fadeout(true, true, 0, 60)
WaitTime(0.5)
DeleteAllEnemy()
WaitFade()
do
  local local1 = {}
  local local2, local3, local4
  LoadMesData("s0044j.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1013-1027
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function PushBackUnit(unit, stepX, stepZ) -- lines 1031-1069
    local1.BACK_X = stepX
    local1.BACK_Z = stepZ
    local1.UNIT = unit
    local1.COUNT = 0
    local1.ax, local1.ay, local1.az = GetUnitPos(local1.UNIT)
    local1.cnt = 10
    while local1.cnt > 0 do
      local1.ax = local1.ax + local1.BACK_X
      local1.az = local1.az + local1.BACK_Z
      SetUnitPos(local1.UNIT, local1.ax, local1.ay, local1.az)
      WaitFrame(1)
      local1.cnt = local1.cnt - 1
    end
  end

  local function PlacePartyNearHero() -- lines 1073-1129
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

  HideParty(1, true)
  HideParty(2, true)
  SetUnitPos(0, 16, 0.0078, 9.33)
  local2, local3, local4 = GetUnitPos(0)
  local1.BOSSa = LoadUnit(19, 70)
  local1.LICIRU = LoadUnit(4, 1)
  local1.HEROINE = LoadUnit(1, 66)
  SetUnitDir(0, 0)
  SetUnitDir(local1.LICIRU, 1)
  SetUnitDir(local1.HEROINE, 0)
  SetUnitDir(local1.BOSSa, 3)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  local2, local3, local4 = GetUnitPos(0)
  SetUnitPos(local1.HEROINE, local2 + 0.25, local3, local4 - 0.2)
  SetUnitPos(local1.LICIRU, local2 - 0.3, local3, local4 + 2)
  SetUnitPos(local1.BOSSa, local2, local3, local4 + 2.3)
  SetUnitAlpha(local1.BOSSa, 0, 0)
  RegistEnemyAnnihilationScript("/script/sub01/sub_0044c.lbn")
  SetEventMoveSpeedRate(local1.BOSSa, 0.6)
  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  local1.WAIT_TENGO = 0.4
  local1.WAIT_LONG = 1.5
  local1.WAIT_NORMAL = 1
  local1.WAIT_SHORT = 0.7
  local1.DEMOCAMERA_Z = 0.3
  local1.FLAME_CAMERA_TOPFAST = 20
  local1.FLAME_CAMERA_FAST = 30
  local1.FLAME_CAMERA_NORMAL = 45
  local1.FLAME_CAMERA_LATE = 60
  local1.EMOON_NORMAL = 96
  local1.EMOON_NIGHTINFO = local1.EMOON_NORMAL
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.HEROINE)
  SetCameraPos(local2, local3, local4 + -0.25)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  local2, local3, local4 = GetUnitPos(local1.LICIRU)
  MoveCamera(30, local2, local3, local4 + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  local2, local3, local4 = GetMidpoint(0, local1.HEROINE)
  MoveCamera(30, local2, local3, local4 + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetUnitDir(0, 2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(1)
  SetUnitMotion(local1.LICIRU, 8)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  SetUnitAlpha(local1.BOSSa, 1, 0)
  SetBgmVolume(0, 120)
  SetMes(4)
  WaitTime(0.5)
  SetUnitDir(0, 0)
  StartAutoEmotion(0, 0, 1)
  StartAutoEmotion(local1.HEROINE, 0, 1)
  PlaySe(41)
  WaitTime(0.2)
  local2, local3, local4 = GetMidpoint(local1.LICIRU, local1.BOSSa)
  MoveCamera(20, local2, local3, local4 + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  PlayBgm(27)
  SetFieldBgmNo(27)
  SetMes(5)
  WaitTime(0.5)
  local2, local3, local4 = GetMidpoint(0, local1.HEROINE)
  MoveCamera(30, local2, local3, local4 + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(6)
  WaitTime(0.5)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.HEROINE, 2)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.HEROINE)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  OffGameFlag(4000)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  Fadein(true, true, 60)
  WaitFade()
end
