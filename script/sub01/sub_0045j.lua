Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4
  PlayBgm(13)
  LoadMesData("s0045j.msg")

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

  DispExtraCharacter(false)
  local1.UNITID = GetGuildKafra()
  local1.RUCIFY = LoadUnit(2, 1)
  local1.KAFRA = LoadUnit(20, local1.UNITID)
  SetUnitPos(local1.KAFRA, 0.16999999999999998, 0.007812, 0.327)
  local2, local3, local4 = GetUnitPos(local1.KAFRA)
  SetUnitPos(0, local2 - 0.5, local3, local4 + 0.3)
  SetUnitPos(local1.RUCIFY, local2 - 0.3, local3, local4 + 0.5)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("カプラ職員", "Kafra Staff　", "Kafra Staff　", local1.KAFRA)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  SetUnitDir(0, 2)
  SetUnitDir(local1.RUCIFY, 2)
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
  local1.EMOON_KAFRA = local1.EMOON_NORMAL
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.KAFRA)
  SetCameraPos(local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(local1.RUCIFY, 2, local1.EMOON_NORMAL)
  WaitTime(local1.WAIT_NORMAL)
  EndEmotion(local1.RUCIFY)
  WaitTime(local1.WAIT_TENGO)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  local2, local3, local4 = GetUnitPos(local1.RUCIFY)
  MoveCamera(local1.FLAME_CAMERA_FAST, local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(local1.WAIT_TENGO)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  local2, local3, local4 = GetMidpoint(0, local1.KAFRA)
  MoveCamera(local1.FLAME_CAMERA_NORMAL, local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(local1.WAIT_TENGO)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(0, 1, local1.EMOON_NORMAL)
  WaitTime(local1.WAIT_NORMAL)
  EndEmotion(0)
  WaitTime(local1.WAIT_TENGO)
  SetMes(7)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  SetUnitDir(local1.RUCIFY, 3)
  WaitTime(local1.WAIT_TENGO)
  SetMes(8)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(849)
  SetMainQuestID(34)
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.KAFRA)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(9)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  ChangeMap(5, 0, 0)
  Fadein(true, true, 60)
  WaitFade()
end
