Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4
  LoadMesData("s0064b.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1019-1033
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function PushBackUnit(unit, stepX, stepZ) -- lines 1037-1075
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
  local1.RUCIFY = LoadUnit(2, 1)
  local2 = -0.347412
  local3 = 0.007812
  local4 = 0.628662
  SetUnitPos(0, local2, local3, local4)
  local2, local3, local4 = GetUnitPos(0)
  SetUnitPos(local1.RUCIFY, local2 + 0.25, local3, local4 + 0 + 0.3)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  SetUnitDir(0, 1)
  SetUnitDir(local1.RUCIFY, 3)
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
  ChangeCameraDist(120)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.RUCIFY)
  SetCameraPos(local2, local3, local4 + -0.25)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(0.5)
  StartAutoEmotion(0, 10, 3)
  WaitTime(3)
  SetMes(0)
  WaitTime(0.5)
  StartEmotion(local1.RUCIFY, 1)
  PlaySe(54)
  WaitTime(1)
  EndEmotion(local1.RUCIFY)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  StartEmotion(local1.RUCIFY, 22)
  WaitTime(1)
  EndEmotion(local1.RUCIFY)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.5)
  MoveUnit(local1.RUCIFY, 0.5, 0, 0.5, true)
  WaitMoveUnit(local1.RUCIFY)
  local2, local3, local4 = GetUnitPos(0)
  MoveCamera(30, local2, local3, local4 + -0.25)
  ChangeCameraDist(110, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitDir(0, 0)
  WaitTime(1)
  StartEmotion(0, 10)
  WaitTime(1)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  SetMes(7)
  EndEmotion(0)
  WaitTime(0.5)
  MoveUnit(local1.RUCIFY, -0.5, 0, -0.5, true)
  WaitMoveUnit(local1.RUCIFY)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  ChangeCameraDist(120, 30)
  SetUnitDir(0, 1)
  WaitTime(0.5)
  StartEmotion(0, 1)
  PlaySe(54)
  WaitTime(1)
  EndEmotion(0)
  SetMes(9)
  WaitTime(0.5)
  local2, local3, local4 = GetMidpoint(0, local1.RUCIFY)
  MoveCamera(30, local2, local3, local4 + -0.25)
  SetMes(10)
  WaitTime(0.5)
  local2, local3, local4 = GetMidpoint(0, local1.RUCIFY)
  MoveCamera(30, local2, local3, local4 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  StartEmotion(0, 1)
  PlaySe(54)
  WaitTime(1)
  EndEmotion(0)
  SetMes(11)
  WaitTime(0.5)
  local2, local3, local4 = GetUnitPos(0)
  MoveCamera(30, local2, local3, local4 + -0.25)
  ChangeCameraDist(110, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  WaitTime(0.5)
  local2, local3, local4 = GetMidpoint(0, local1.RUCIFY)
  MoveCamera(30, local2, local3, local4 + -0.25)
  ChangeCameraDist(130, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  OnGameFlag(1334)
  SetQuestID(64)
  SetQuestTown(5)
  SetMes(14)
  WaitTime(0.5)
  SetMes(15)
  WaitTime(0.5)
  SetMes(16)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(1333)
  UnloadUnit(local1.RUCIFY)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(9)
  SetFieldBgmNo(9)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  Fadein(true, true, 60)
  WaitFade()
end
