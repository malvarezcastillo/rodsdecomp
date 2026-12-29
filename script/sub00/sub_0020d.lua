Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 1003-1059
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

  local local3, local4, local5

  local function JumpUnit(unit, height) -- lines 1065-1087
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

  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0020d.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1103-1117
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function PushBackUnit(unit, stepX, stepZ) -- lines 1121-1159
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

  local1.UNITID = 56
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.UNITID))
  local1.Z = local1.Z + -0.25 + 0.25
  local1.X = local1.X - 0.2
  DispExtraCharacter(false)
  local1.OTTARU = LoadUnit(20, local1.UNITID)
  local1.RUCIFY = LoadUnit(2, 1)
  local1.HEROINE = LoadUnit(1, 32)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("オッタル ", "Attar　", "Attar　", local1.OTTARU)
  SetUnitPos(local1.OTTARU, local1.X, local1.Y, local1.Z)
  local3, local4, local5 = GetUnitPos(local1.OTTARU)
  SetUnitPos(0, local3 + 1.2, local4, local5 + 0.3)
  SetUnitPos(local1.RUCIFY, local3 + 1.1, local4, local5 + 0.6)
  SetUnitPos(local1.HEROINE, local3 + 0.9, local4, local5 + 0.2)
  SetUnitDir(0, 0)
  SetUnitDir(local1.RUCIFY, 3)
  SetUnitDir(local1.HEROINE, 0)
  SetUnitDir(local1.OTTARU, 0)
  HideParty(1, true)
  HideParty(2, true)
  OnGameFlag(4001)
  OnGameFlag(4000)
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
  local1.EMOON_OTTARU = 90
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local3, local4, local5 = GetMidpoint(local1.OTTARU, local1.OTTARU)
  SetCameraPos(local3, local4, local5 + -0.25)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(1)
  StartAutoEmotion(local1.OTTARU, 19, 2)
  PlaySe(52)
  WaitTime(1)
  SetMes(0)
  WaitTime(0.5)
  local3, local4, local5 = GetUnitPos(0)
  MoveCamera(local1.FLAME_CAMERA_NORMAL, local3 - 0.1, local4, local5 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(0.5)
  StartAutoEmotion(0, 1, 1)
  PlaySe(54)
  SetMes(1)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  local3, local4, local5 = GetUnitPos(local1.OTTARU)
  MoveCamera(30, local3, local4, local5 + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetUnitDir(local1.OTTARU, 1)
  StartAutoEmotion(local1.OTTARU, 0, 1)
  PlaySe(41)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  local3, local4, local5 = GetUnitPos(0)
  MoveCamera(30, local3, local4, local5 - 0.1 + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  PlaySe(54)
  StartAutoEmotion(0, 1, 1)
  SetEventMoveSpeedRate(0, 0.5)
  SetEventMoveSpeedRate(local1.HEROINE, 0.5)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.5)
  MoveUnit(0, -0.6, 0, -0.3, true)
  MoveUnit(local1.HEROINE, -0.6, 0, -0.3, true)
  MoveUnit(local1.RUCIFY, -0.6, 0, -0.3, true)
  MoveCamera(80, -0.6, 0, -0.3, true)
  WaitMoveUnit(0)
  WaitTime(0.2)
  SetUnitDir(0, 7)
  SetUnitDir(local1.HEROINE, 0)
  WaitTime(1)
  MoveCamera(20, -21.2623, 0.5078, -9.6804)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  local3, local4, local5 = GetMidpoint(0, local1.OTTARU)
  MoveCamera(local1.FLAME_CAMERA_NORMAL, local3, local4, local5 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  StartAutoEmotion(local1.OTTARU, 15, 4)
  JumpUnit(local1.OTTARU, 0.5)
  JumpUnit(local1.OTTARU, 0.5)
  SetMes(6)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  StartAutoEmotion(local1.OTTARU, 15, 2)
  JumpUnit(local1.OTTARU, 0.5)
  SetMes(8)
  WaitTime(0.5)
  StartAutoEmotion(0, 0, 1)
  StartAutoEmotion(local1.HEROINE, 0, 1)
  StartAutoEmotion(local1.RUCIFY, 0, 1)
  PlaySe(41)
  WaitTime(1.5)
  SetMes(9)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(1.5)
  StartAutoEmotion(0, 5, 1)
  PlaySe(55)
  WaitTime(1.5)
  local1.VISERUK = LoadUnit(3, 5)
  local3, local4, local5 = GetUnitPos(local1.OTTARU)
  SetUnitPos(local1.VISERUK, local3 + 0.2, local4, local5 + 1.2)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  SetUnitDir(local1.VISERUK, 3)
  SetMes(11)
  WaitTime(0.5)
  SetUnitDir(local1.RUCIFY, 0)
  SetUnitDir(0, 0)
  StartAutoEmotion(0, 0, 1)
  StartAutoEmotion(local1.RUCIFY, 0, 1)
  StartAutoEmotion(local1.OTTARU, 0, 1)
  PlaySe(41)
  SetUnitDir(local1.VISERUK, 2)
  MoveUnit(local1.VISERUK, 0, 0, -0.7, true)
  WaitMoveUnit(local1.VISERUK)
  local3, local4, local5 = GetUnitPos(local1.VISERUK)
  MoveCamera(local1.FLAME_CAMERA_FAST, local3, local4, local5 - 0.1 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(0.3)
  SetMes(12)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  local3, local4, local5 = GetMidpoint(0, local1.OTTARU)
  MoveCamera(local1.FLAME_CAMERA_NORMAL, local3, local4, local5 + 0.1 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  JumpUnit(local1.OTTARU, 0.5)
  JumpUnit(local1.OTTARU, 0.5)
  SetMes(14)
  WaitTime(0.5)
  local3, local4, local5 = GetUnitPos(local1.VISERUK)
  MoveCamera(local1.FLAME_CAMERA_FAST, local3, local4, local5 - 0.1 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  SetMes(15)
  WaitTime(0.5)
  local3, local4, local5 = GetMidpoint(0, local1.OTTARU)
  MoveCamera(local1.FLAME_CAMERA_NORMAL, local3, local4, local5 + 0.1 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(16)
  WaitTime(1)
  local3, local4, local5 = GetUnitPos(local1.VISERUK)
  MoveCamera(local1.FLAME_CAMERA_FAST, local3, local4, local5 - 0.1 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitDir(local1.VISERUK, 2)
  WaitTime(0.5)
  SetMes(17)
  WaitTime(0.5)
  local3, local4, local5 = GetMidpoint(0, local1.OTTARU)
  MoveCamera(local1.FLAME_CAMERA_NORMAL, local3, local4, local5 + 0.1 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(0.3)
  StartAutoEmotion(0, 1, 1)
  PlaySe(54)
  WaitTime(0.5)
  SetMes(18)
  WaitTime(0.5)
  local3, local4, local5 = GetUnitPos(local1.VISERUK)
  MoveCamera(local1.FLAME_CAMERA_FAST, local3, local4, local5 - 0.1 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(0.3)
  SetMes(19)
  WaitTime(0.5)
  local3, local4, local5 = GetMidpoint(0, local1.OTTARU)
  MoveCamera(local1.FLAME_CAMERA_NORMAL, local3, local4, local5 + 0.1 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  StartAutoEmotion(local1.OTTARU, 0, 1)
  PlaySe(41)
  WaitTime(0.5)
  SetMes(20)
  WaitTime(0.5)
  local3, local4, local5 = GetUnitPos(local1.VISERUK)
  MoveCamera(local1.FLAME_CAMERA_FAST, local3, local4, local5 - 0.1 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(21)
  WaitTime(0.5)
  local3, local4, local5 = GetMidpoint(0, local1.OTTARU)
  MoveCamera(local1.FLAME_CAMERA_NORMAL, local3, local4, local5 + 0.1 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(22)
  WaitTime(0.5)
  StartAutoEmotion(local1.OTTARU, 17, 1)
  PlaySe(53)
  WaitTime(0.5)
  SetMes(23)
  WaitTime(0.5)
  SetMes(24)
  WaitTime(0.5)
  local3, local4, local5 = GetUnitPos(local1.VISERUK)
  MoveCamera(local1.FLAME_CAMERA_FAST, local3, local4, local5 - 0.1 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(25)
  WaitTime(0.5)
  SetMes(26)
  WaitTime(0.5)
  StartAutoEmotion(local1.RUCIFY, 0, 2)
  PlaySe(41)
  WaitTime(0.5)
  SetMes(27)
  WaitTime(0.5)
  SetMes(28)
  WaitTime(0.5)
  local3, local4, local5 = GetMidpoint(0, local1.OTTARU)
  MoveCamera(local1.FLAME_CAMERA_NORMAL, local3, local4, local5 + 0.1 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(29)
  WaitTime(0.5)
  StartAutoEmotion(local1.RUCIFY, 10, 1.5)
  WaitTime(2)
  SetMes(30)
  WaitTime(0.5)
  local3, local4, local5 = GetUnitPos(local1.OTTARU)
  MoveCamera(local1.FLAME_CAMERA_FAST, local3 + 0.2, local4, local5 + 0.1 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  StartAutoEmotion(local1.OTTARU, 10, 1.5)
  WaitTime(2)
  SetMes(31)
  WaitTime(0.5)
  local3, local4, local5 = GetUnitPos(local1.VISERUK)
  MoveCamera(local1.FLAME_CAMERA_FAST, local3, local4, local5 - 0.1 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  SetUnitDir(local1.VISERUK, 3)
  WaitTime(1)
  SetMes(32)
  WaitTime(0.5)
  SetMes(33)
  WaitTime(0.5)
  local3, local4, local5 = GetUnitPos(local1.OTTARU)
  MoveCamera(local1.FLAME_CAMERA_FAST, local3 + 0.2, local4, local5 + 0.1 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  StartAutoEmotion(local1.OTTARU, 24, 2)
  WaitTime(0.5)
  SetMes(34)
  WaitTime(0.5)
  local3, local4, local5 = GetMidpoint(0, local1.OTTARU)
  MoveCamera(local1.FLAME_CAMERA_NORMAL, local3, local4, local5 + 0.1 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  StartAutoEmotion(0, 15, 3)
  WaitTime(0.5)
  SetMes(35)
  WaitTime(0.5)
  local3, local4, local5 = GetUnitPos(local1.VISERUK)
  MoveCamera(local1.FLAME_CAMERA_FAST, local3, local4, local5 - 0.1 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(36)
  WaitTime(0.5)
  local3, local4, local5 = GetUnitPos(local1.OTTARU)
  MoveCamera(local1.FLAME_CAMERA_FAST, local3 + 0.2, local4, local5 + 0.1 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(0.5)
  StartAutoEmotion(local1.OTTARU, 6, 2)
  WaitTime(0.5)
  SetMes(37)
  WaitTime(0.5)
  JumpUnit(local1.OTTARU, 0.5)
  SetMes(38)
  WaitTime(0.5)
  local3, local4, local5 = GetUnitPos(local1.VISERUK)
  MoveCamera(local1.FLAME_CAMERA_FAST, local3, local4, local5 - 0.1 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(39)
  WaitTime(0.5)
  SetUnitDir(local1.VISERUK, 2)
  SetMes(40)
  WaitTime(0.5)
  local3, local4, local5 = GetMidpoint(0, local1.OTTARU)
  MoveCamera(local1.FLAME_CAMERA_NORMAL, local3, local4, local5 + 0.1 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  StartAutoEmotion(0, 17, 1)
  PlaySe(53)
  WaitTime(0.5)
  SetMes(41)
  WaitTime(0.5)
  SetMes(42)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(1913)
  SetMainQuestID(15)
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.VISERUK)
  UnloadUnit(local1.OTTARU)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(60)
  local3, local4, local5 = GetUnitPos(0)
  PlayBgm(5)
  ChangeMap(8, 0, 0)
  SetUnitPos(0, local3, local4, local5)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  OffGameFlag(4000)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  Fadein(true, true, 60)
  WaitFade()
end
