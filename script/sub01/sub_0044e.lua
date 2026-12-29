Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4
  LoadMesData("s0044e.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1011-1025
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function PushBackUnit(unit, stepX, stepZ) -- lines 1029-1067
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

  local function JumpUnit(unit, height) -- lines 1069-1091
    local1.t = {
      0.1,
      0.09,
      0.08,
      0.07,
      0.06,
      0.05,
      0.04,
      0.03,
      0.02,
      0.01,
      0,
      -0.01,
      -0.02,
      -0.03,
      -0.04,
      -0.05,
      -0.06,
      -0.07,
      -0.08,
      -0.09,
      -0.1
    }
    local1.cnt = 1
    local1.py = 0
    local1.jx, local1.jy, local1.jz = GetUnitOffset(unit)
    while local1.cnt < 22 do
      local1.py = local1.py + local1.t[local1.cnt] * 0.5 * height
      SetUnitOffset(unit, local1.jx, local1.jy + local1.py, local1.jz)
      local1.cnt = local1.cnt + 1
      WaitFrame(1)
    end
  end

  DispExtraCharacter(false)
  local1.HEROINE = LoadUnit(20, 66)
  local1.LICIRU = LoadUnit(4, 1)
  local2 = -0.347412
  local3 = 0.007812
  local4 = 0.628662
  SetUnitPos(0, local2, local3, local4)
  local2, local3, local4 = GetUnitPos(0)
  SetUnitPos(local1.HEROINE, local2 + 0.9, local3, local4 - 0.9)
  SetUnitPos(local1.LICIRU, local2 + 0.75, local3, local4 + 0.55)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  SetUnitDir(0, 1)
  SetUnitDir(local1.HEROINE, 0)
  SetUnitDir(local1.LICIRU, 1)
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
  ChangeCameraDist(100, 1)
  EventCameraMode()
  local2, local3, local4 = GetUnitPos(local1.LICIRU)
  SetCameraPos(local2 - 0, local3, local4 - 0 + -0.25)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(1)
  StartAutoEmotion(local1.LICIRU, 10, 1.5)
  WaitTime(2)
  WaitTime(0.5)
  ChangeCameraDist(130, 60)
  WaitTime(0.5)
  SetEventMoveSpeedRate(0, 0.4)
  MoveUnit(0, 0.4, 0, 0.3, true)
  WaitMoveUnit(0)
  StartAutoEmotion(0, 1, 1)
  PlaySe(54)
  WaitTime(0.5)
  local2, local3, local4 = GetMidpoint(0, local1.LICIRU)
  MoveCamera(30, local2, local3, local4 + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(0)
  WaitTime(0.5)
  SetUnitDir(local1.LICIRU, 3)
  PlaySe(41)
  StartAutoEmotion(local1.LICIRU, 0, 1)
  WaitTime(1)
  SetMes(1)
  WaitTime(0.5)
  StartEmotion(local1.LICIRU, 15)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  StartAutoEmotion(0, 5, 1)
  PlaySe(55)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  PlaySe(41)
  JumpUnit(local1.LICIRU, 0.3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.LICIRU, 0.7)
  MoveUnit(local1.LICIRU, 0.2, 0, 0.3, true)
  WaitMoveUnit(0)
  SetUnitAlpha(local1.LICIRU, 0, 1)
  WaitTime(1)
  EndEmotion(local1.LICIRU)
  local2, local3, local4 = GetUnitPos(0)
  MoveCamera(30, local2, local3, local4 + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  StartEmotion(0, 10)
  WaitTime(2)
  local2, local3, local4 = GetUnitPos(0)
  MoveUnit(local1.HEROINE, local2 + 0.25, local3, local4 - 0.2)
  SetMes(5)
  EndEmotion(0)
  WaitTime(0.5)
  SetUnitDir(0, 2)
  local2, local3, local4 = GetMidpoint(0, local1.HEROINE)
  MoveCamera(30, local2, local3, local4 + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(6)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  StartAutoEmotion(0, 1, 1)
  PlaySe(54)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  SetUnitMotion(local1.HEROINE, 6)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  SetMes(11)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  SetMes(14)
  WaitTime(0.5)
  SetMes(15)
  WaitTime(0.5)
  SetMes(16)
  WaitTime(0.5)
  SetUnitMotion(local1.HEROINE, 6)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  WaitTime(1)
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(825)
  OnGameFlag(826)
  SetMainQuestID(38)
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.HEROINE)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(9)
  SetFieldBgmNo(9)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  GuildPartyOut(4)
  ChangeMap(5, 0, 0)
  CharCameraMode(0)
  Fadein(true, true, 60)
  WaitFade()
end
