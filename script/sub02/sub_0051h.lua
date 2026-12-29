Fadeout(true, true, 0, 60)
WaitFade()
DeleteAllEnemy()
do
  local local1 = {}
  local1.x, local1.y, local1.z = 0

  local function GetMidpoint(unit1, unit2) -- lines 1000-1006
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function ReadUnitPos(unit) -- lines 1008-1009
    local1.x, local1.y, local1.z = GetUnitPos(unit)
  end

  local function JumpUnit(unit, height) -- lines 1011-1022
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

  local function MoveCameraToUnit(unit, duration) -- lines 1025-1027
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1029-1035
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1037-1040
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function PlacePartyNearHero() -- lines 1043-1074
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

  LoadMesData("s0051h.msg")
  HideParty(1, true)
  HideParty(2, true)
  local1.LICIRU = LoadUnit(4, 19)
  local1.NATU = LoadUnit(21, 98)
  local1.TARO = LoadUnit(19, 94)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ナツメ ", "Natsume　", "Natsume　", local1.NATU)
  RegistTalkInfoL("ナツメ ", "Natsume　", "Natsume　", local1.TARO, 50)
  WaitMoveUnit(0)
  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  SetUnitScriptFile(local1.TARO, "/script/sub02/sub_0051i.lbn")
  EventCameraMode()
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  SetEventMoveSpeedRate(local1.LICIRU, 0.6)
  SetEventMoveSpeedRate(local1.NATU, 0.6)
  SetEventMoveSpeedRate(0, 0.6)
  SetUnitDir(0, 3)
  SetUnitDir(local1.LICIRU, 3)
  SetUnitDir(local1.NATU, 1)
  SetUnitDir(local1.TARO, 1)
  SetUnitPos(0, -14.2, 0.0078, 1)
  SetUnitPos(local1.LICIRU, -14.2, 0.0078, 0.6)
  SetUnitPos(local1.NATU, -16.2, 0.0078, -2.4)
  SetUnitPos(local1.TARO, 0, -1, 0)
  SetCameraPos(-14.6, 0.0078, -0.15)
  MoveUnit(local1.LICIRU, -14.5, 0.0078, 0.2)
  MoveUnit(0, -14.6, 0.0078, 0.4)
  Fadein(true, false, 60)
  WaitFade()
  StartEmotion(local1.LICIRU, 0, 96, true)
  SetMes(0)
  WaitTime(0.5)
  EndEmotion(local1.LICIRU)
  MoveCamera(30, -15.7, 0.0078, -2.15)
  MoveUnit(local1.NATU, -15.8, 0.0078, -2)
  WaitMoveCamera()
  StartEmotion(local1.NATU, 0, 96, true)
  SetMes(1)
  WaitTime(0.5)
  EndEmotion(local1.NATU)
  SetEventMoveSpeedRate(local1.LICIRU, 1)
  SetEventMoveSpeedRate(local1.NATU, 1)
  SetEventMoveSpeedRate(0, 1)
  local1.x, local1.y, local1.z = GetUnitPos(local1.NATU)
  MoveUnit(local1.LICIRU, local1.x + 0.5, local1.y, local1.z + 0.5)
  WaitTime(0.5)
  MoveUnit(0, local1.x + 0.3, local1.y, local1.z + 0.6)
  MoveCamera(30, local1.x + 0.25, local1.y, local1.z + 0.3 + -0.25)
  ReadUnitPos(local1.LICIRU)
  CreateEffect(local1.x, local1.y, local1.z, 2, 245)
  SetMes(2)
  WaitTime(0.5)
  MoveCameraToUnit(local1.NATU, 20)
  WaitMoveCamera()
  WaitTime(0.1)
  ReadUnitPos(local1.NATU)
  CreateEffect(local1.x, local1.y, local1.z, 2, 245)
  SetMes(3)
  WaitTime(0.5)
  MoveCameraBetween(local1.LICIRU, local1.NATU, 20)
  WaitMoveCamera()
  WaitTime(0.1)
  MoveUnit(local1.LICIRU, -0.11, 0, -0.11, true)
  StartEmotion(local1.LICIRU, 7, 96, true)
  SetMes(4)
  WaitTime(0.5)
  MoveUnit(local1.NATU, 0.11, 0, 0.11, true)
  StartEmotion(local1.NATU, 7, 96, true)
  SetMes(5)
  WaitTime(0.5)
  MoveCameraToUnit(local1.LICIRU, 10)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  MoveCameraToUnit(local1.NATU, 20)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  MoveCameraBetween(local1.LICIRU, local1.NATU, 60)
  WaitTime(0.5)
  StartEmotion(0, 5)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  EndEmotion(0)
  WaitTime(0.5)
  WaitTime(0.5)
  EndEmotion(local1.LICIRU)
  EndEmotion(local1.NATU)
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitDir(local1.NATU, 3)
  WaitTime(0.5)
  StartAutoEmotion(local1.NATU, 36, 1)
  PlaySe(55)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  SetUnitDir(local1.NATU, 1)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  MoveCameraToUnit(local1.LICIRU, 10)
  StartEmotion(local1.LICIRU, 0, 96, true)
  WaitTime(0.7)
  EndEmotion(local1.LICIRU)
  SetUnitDir(0, 2)
  WaitTime(0.5)
  StartEmotion(local1.LICIRU, 15, 96, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  local1.cnt = 20
  while local1.cnt > 0 do
    local1.x = local1.x + 0.003
    local1.z = local1.z + 0.003
    SetUnitPos(local1.LICIRU, local1.x, 0.0078, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  MoveCameraBetween(local1.LICIRU, local1.NATU, 60)
  WaitMoveCamera()
  WaitTime(0.5)
  StartEmotion(local1.NATU, 10)
  WaitTime(1.5)
  EndEmotion(local1.NATU)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  EndEmotion(local1.LICIRU)
  SetMesAsync(14)
  JumpUnit(local1.LICIRU, 0.5)
  WaitMes()
  WaitTime(0.5)
  ReadUnitPos(local1.LICIRU)
  CreateEffect(local1.x, local1.y, local1.z, 2, 245)
  SetMes(15)
  WaitTime(0.5)
  SetUnitDir(local1.LICIRU, 0)
  WaitTime(0.5)
  MoveCameraBetween(0, local1.LICIRU, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(16)
  WaitTime(0.5)
  MoveCameraToUnit(local1.NATU, 20)
  StartEmotion(local1.NATU, 0, 96, true)
  SetMesAsync(17)
  local1.x, local1.y, local1.z = GetUnitPos(local1.NATU)
  local1.cnt = 30
  while local1.cnt > 0 do
    local1.x = local1.x - 0.002
    local1.z = local1.z - 0.002
    SetUnitPos(local1.NATU, local1.x, 0.0078, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  WaitMes()
  WaitTime(0.5)
  EndEmotion(local1.NATU)
  WaitTime(0.5)
  StartEmotion(local1.NATU, 15, 96, false)
  SetMes(18)
  WaitTime(0.5)
  SetUnitDir(local1.LICIRU, 3)
  MoveCameraToUnit(local1.LICIRU, 20)
  WaitMoveCamera()
  WaitTime(0.5)
  StartEmotion(0, 10, 96, false)
  SetMes(19)
  WaitTime(0.5)
  SetMes(20)
  WaitTime(0.5)
  SetMes(21)
  WaitTime(0.5)
  MoveCameraToUnit(local1.NATU, 20)
  WaitMoveCamera()
  WaitTime(0.1)
  SetMes(22)
  WaitTime(0.5)
  MoveCameraBetween(local1.LICIRU, 0, 20)
  WaitMoveCamera()
  WaitTime(0.5)
  EndEmotion(0)
  SetMes(23)
  WaitTime(0.2)
  SetMes(24)
  WaitTime(0.5)
  EndEmotion(local1.NATU)
  SetUnitDir(local1.LICIRU, 0)
  StartEmotion(local1.LICIRU, 0, 96, true)
  WaitTime(0.5)
  SetMes(25)
  WaitTime(0.5)
  EndEmotion(local1.LICIRU)
  SetMes(26)
  WaitTime(0.5)
  SetMes(27)
  WaitTime(0.5)
  SetMes(28)
  WaitTime(0.5)
  MoveCameraToUnit(local1.LICIRU, 10)
  WaitMoveCamera()
  WaitTime(0.1)
  StartEmotion(local1.LICIRU, 15, 96, false)
  SetMes(29)
  WaitTime(0.5)
  MoveCameraToUnit(0, 15)
  WaitMoveCamera()
  WaitTime(0.1)
  SetMes(30)
  WaitTime(0.5)
  EndEmotion(local1.LICIRU)
  SetUnitDir(0, 3)
  WaitTime(0.5)
  MoveCameraBetween(local1.NATU, 0, 45)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(31)
  WaitTime(0.5)
  StartEmotion(local1.NATU, 5)
  WaitTime(0.5)
  SetMes(32)
  WaitTime(0.5)
  EndEmotion(local1.NATU)
  MoveCameraToUnit(local1.LICIRU, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  StartEmotion(local1.LICIRU, 5)
  PlaySe(55)
  WaitTime(0.5)
  SetMes(33)
  WaitTime(0.5)
  EndEmotion(local1.LICIRU)
  MoveCameraToUnit(local1.NATU, 20)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitMotion(local1.NATU, 2)
  SetUnitFixMotionFlag(local1.NATU, false)
  SetMes(34)
  WaitTime(0.5)
  MoveCameraToUnit(local1.LICIRU, 20)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitMotion(local1.LICIRU, 2)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  SetUnitDir(local1.LICIRU, 3)
  WaitTime(0.5)
  SetMes(35)
  WaitTime(0.5)
  MoveCameraBetween(local1.LICIRU, local1.NATU, 45)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(36)
  WaitTime(0.5)
  Fadeout(true, false, 1, 1)
  WaitFade()
  ReadUnitPos(local1.NATU)
  CreateEffect(local1.x, local1.y, local1.z, 2, 88)
  PlaySe(154)
  Fadein(true, false, 10)
  MoveCameraToUnit(local1.LICIRU, 1)
  WaitTime(0.3)
  StartAutoEmotion(local1.LICIRU, 0, 1, 96, false)
  StartAutoEmotion(0, 0, 1, 96, false)
  SetUnitMotion(0, 7)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.LICIRU, 7)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  local1.x2, local1.y2, local1.z2 = GetUnitPos(0)
  local1.cnt = 20
  while local1.cnt > 0 do
    local1.x = local1.x + 0.006
    local1.z = local1.z + 0.004
    local1.x2 = local1.x2 + 0.004
    local1.z2 = local1.z2 + 0.006
    SetUnitPos(local1.LICIRU, local1.x, 0.0078, local1.z)
    SetUnitPos(0, local1.x2, 0.0078, local1.z2)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.LICIRU, 2)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  SetMes(37)
  WaitTime(0.5)
  SetMes(38)
  WaitTime(0.5)
  Fadeout(true, false, 1, 1)
  WaitFade()
  ReadUnitPos(local1.NATU)
  CreateEffect(local1.x, local1.y, local1.z, 2, 88)
  PlaySe(154)
  Fadein(true, false, 10)
  MoveCameraBetween(local1.LICIRU, local1.NATU, 1)
  WaitTime(0.5)
  SetMes(39)
  WaitTime(0.5)
  MoveCameraToUnit(local1.NATU, 60)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  StopBgm(120)
  SetMesAsync(40)
  SetUnitDir(local1.NATU, 2)
  WaitTime(0.1)
  SetUnitDir(local1.NATU, 3)
  WaitTime(0.1)
  SetUnitDir(local1.NATU, 0)
  WaitTime(0.1)
  SetUnitDir(local1.NATU, 1)
  WaitMes()
  WaitTime(0.5)
  StartAutoEmotion(0, 0, 1, 96, true)
  SetMes(41)
  WaitTime(0.5)
  CreateEffect(local1.x, local1.y, local1.z, 2, 243)
  Fadeout(true, false, 1, 1)
  WaitFade()
  ReadUnitPos(local1.NATU)
  CreateEffect(local1.x, local1.y, local1.z, 2, 88)
  PlaySe(114)
  Fadein(true, false, 3)
  MoveCameraToUnit(local1.NATU, 1)
  WaitTime(0.3)
  Fadeout(true, false, 1, 1)
  WaitFade()
  CreateEffect(local1.x, local1.y, local1.z, 2, 88)
  PlaySe(114)
  Fadein(true, false, 3)
  WaitTime(0.5)
  SetUnitMotion(0, 7)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.LICIRU, 7)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  SetMesAsync(42)
  PlaySe(42)
  Fadeout(true, false, 1, 30)
  WaitFade()
  local1.x, local1.y, local1.z = GetUnitPos(local1.NATU)
  SetUnitPos(local1.TARO, local1.x, local1.y, local1.z)
  SetUnitPos(local1.NATU, local1.x, local1.y - 1, local1.z)
  SetUnitDir(local1.TARO, 1)
  ClearMes()
  WaitTime(0.5)
  Fadein(true, false, 30)
  WaitFade()
  WaitTime(1.5)
  PlayBgm(27)
  SetFieldBgmNo(27)
  MoveCameraToUnit(0, 60)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  StartEmotion(local1.LICIRU, 10)
  StartEmotion(0, 10)
  SetMes(43)
  WaitTime(0.5)
  SetMes(44)
  WaitTime(0.5)
  ReadUnitPos(local1.TARO)
  MoveCamera(45, local1.x, local1.y, local1.z - 0.1)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(45)
  WaitTime(0.5)
  SetMes(46)
  WaitTime(0.5)
  SetMes(47)
  WaitTime(0.5)
  WaitTime(0.5)
  StartEmotion(local1.TARO, 25, 50)
  WaitTime(0.5)
  SetMes(48)
  WaitTime(0.5)
  SetMes(49)
  WaitTime(0.5)
  EndEmotion(local1.TARO)
  WaitTime(0.5)
  PlaySe(39)
  JumpUnit(local1.TARO, 0.5)
  SetMes(50)
  WaitTime(0.5)
  EndEmotion(local1.LICIRU)
  EndEmotion(0)
  MoveCameraToUnit(local1.LICIRU, 45)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(51)
  WaitTime(0.5)
  ReadUnitPos(local1.TARO)
  MoveCamera(15, local1.x, local1.y, local1.z - 0.1)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(52)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  HideParty(1, false)
  HideParty(2, false)
  UnloadUnit(local1.NATU)
  UnloadUnit(local1.LICIRU)
  CharCameraMode(0)
  UnloadMesData()
  PlacePartyNearHero()
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
