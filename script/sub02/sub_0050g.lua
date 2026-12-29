Fadeout(true, true, 0, 60)
WaitFade()
DeleteAllEnemy()
do
  local local1 = {}
  local local2, local3, local4

  local function GetMidpoint(unit1, unit2) -- lines 1000-1007
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  LoadMesData("s0050g.msg")
  DispExtraCharacter(false)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  HideParty(1, true)
  HideParty(2, true)
  SetUnitPos(0, 13.9548, 0.0078, -15.0393)
  SetUnitDir(0, 1)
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
  local1.BOSSa = LoadUnit(19, 66)
  local2, local3, local4 = GetUnitPos(0)
  SetUnitPos(local1.BOSSa, local2 + 1, local3, local4)
  SetUnitScriptFile(local1.BOSSa, "/script/sub02/sub_0050h.lbn")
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
  WaitTime(local1.WAIT_TENGO)
  local2, local3, local4 = GetUnitPos(local1.BOSSa)
  MoveCamera(local1.FLAME_CAMERA_LATE, local2, local3, local4 - local1.DEMOCAMERA_Z - 0.2)
  WaitMoveCamera()
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(local1.BOSSa, 0, 140, true)
  WaitTime(local1.WAIT_SHORT)
  EndEmotion(local1.BOSSa)
  WaitTime(local1.WAIT_NORMAL)
  SetUnitMotion(local1.BOSSa, 3)
  PlaySe(67)
  SetUnitFixMotionFlag(local1.BOSSa, false)
  local2, local3, local4 = GetUnitPos(local1.BOSSa)
  WaitTime(0.4)
  PlaySe(141)
  ShakeCamera(30, 0.3)
  CreateEffect(local2 - 0.15, local3, local4, 2, 88, false, 2)
  WaitTime(local1.WAIT_NORMAL)
  SetUnitMotion(local1.BOSSa, 3)
  PlaySe(67)
  SetUnitFixMotionFlag(local1.BOSSa, false)
  WaitTime(0.4)
  PlaySe(141)
  ShakeCamera(30, 0.3)
  CreateEffect(local2 - 0.15, local3, local4, 2, 88, false, 2)
  SetBgmVolume(0, 120)
  WaitTime(local1.WAIT_NORMAL)
  SetUnitMotion(local1.BOSSa, 2)
  SetUnitFixMotionFlag(local1.BOSSa, false)
  WaitTime(local1.WAIT_NORMAL)
  local2, local3, local4 = GetUnitPos(0)
  MoveCamera(local1.FLAME_CAMERA_FAST, local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  StartEmotion(0, 0, local1.EMOON_NORMAL, true)
  WaitTime(local1.WAIT_SHORT)
  PlayBgm(27)
  SetFieldBgmNo(27)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  EndEmotion(0)
  WaitTime(local1.WAIT_TENGO)
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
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
  UnloadMesData()
  Fadein(true, true, 60)
  WaitFade()
end
