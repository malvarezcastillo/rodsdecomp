Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4

  local function PlacePartyNearHero() -- lines 996-1058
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

  local function GetMidpoint(unit1, unit2) -- lines 1060-1067
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  LoadMesData("s0049g.msg")
  DispExtraCharacter(false)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  HideParty(1, true)
  HideParty(2, true)
  SetUnitPos(0, -8.4278, 0.0078, -8.7651)
  SetUnitDir(0, 0)
  local1.WAIT_TENGO = 0.4
  local1.WAIT_LONG = 1.5
  local1.WAIT_NORMAL = 1
  local1.WAIT_SHORT = 0.7
  local1.DEMOCAMERA_Z = 0.3
  local1.FLAME_CAMERA_FAST = 30
  local1.FLAME_CAMERA_NORMAL = 45
  local1.FLAME_CAMERA_LATE = 60
  local1.EMOON_NORMAL = 96
  local1.EMOON_BAT = local1.EMOON_NORMAL
  local1.BOSSa = LoadUnit(19, 17)
  local2, local3, local4 = GetUnitPos(0)
  SetUnitPos(local1.BOSSa, local2 - 1, local3, local4)
  SetUnitScriptFile(local1.BOSSa, "/script/sub01/sub_0049h.lbn")
  SetEventMoveSpeedRate(local1.BOSSa, 0.6)
  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetUnitPos(0)
  SetCameraPos(local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  PlaySe(84)
  WaitTime(0.2)
  PlaySe(84)
  WaitTime(0.2)
  StopBgm(0)
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(0, 1, local1.EMOON_NORMAL)
  PlaySe(54)
  WaitTime(local1.WAIT_NORMAL)
  EndEmotion(0)
  WaitTime(local1.WAIT_TENGO)
  local2, local3, local4 = GetUnitPos(local1.BOSSa)
  MoveCamera(local1.FLAME_CAMERA_LATE, local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(local1.WAIT_NORMAL)
  local2, local3, local4 = GetUnitPos(0)
  MoveCamera(local1.FLAME_CAMERA_NORMAL, local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(local1.WAIT_TENGO)
  SetMes(0)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  local2, local3, local4 = GetUnitPos(local1.BOSSa)
  MoveCamera(local1.FLAME_CAMERA_NORMAL, local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(local1.BOSSa, 3, local1.EMOON_BAT)
  WaitTime(local1.WAIT_LONG)
  EndEmotion(local1.BOSSa)
  WaitTime(local1.WAIT_TENGO)
  local2, local3, local4 = GetUnitPos(local1.BOSSa)
  MoveUnit(local1.BOSSa, local2 - 0.2, local3, local4)
  PlaySe(84)
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(local1.BOSSa, 3, local1.EMOON_BAT)
  WaitTime(local1.WAIT_LONG)
  EndEmotion(local1.BOSSa)
  WaitTime(local1.WAIT_TENGO)
  local2, local3, local4 = GetUnitPos(local1.BOSSa)
  MoveUnit(local1.BOSSa, local2 + 0.2, local3, local4)
  PlaySe(84)
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(local1.BOSSa, 3, local1.EMOON_BAT)
  WaitTime(local1.WAIT_LONG)
  EndEmotion(local1.BOSSa)
  SetMes(2)
  WaitTime(0.5)
  PlayBgm(27)
  SetFieldBgmNo(27)
  WaitTime(local1.WAIT_TENGO)
  local2, local3, local4 = GetUnitPos(0)
  MoveCamera(local1.FLAME_CAMERA_FAST, local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  StartEmotion(0, 0, local1.EMOON_NORMAL, true)
  WaitTime(local1.WAIT_SHORT)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  EndEmotion(0)
  WaitTime(local1.WAIT_TENGO)
  SetMes(3)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ClearTalkInfo()
  DispExtraCharacter(true)
  HideParty(1, false)
  HideParty(2, false)
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  OffGameFlag(4000)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  PlacePartyNearHero()
  UnloadMesData()
  Fadein(true, true, 60)
  WaitFade()
end
