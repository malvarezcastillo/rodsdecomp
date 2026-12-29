do
  local local1 = {}

  local function GetMidpoint(unit1, unit2) -- lines 1011-1023
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function JumpUnit(unit, height) -- lines 1027-1049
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

  local function SpinUnit(unit) -- lines 1051-1091
    local1.dir = GetUnitDir(unit)
    local1.dir2 = local1.dir + 1
    local1.dir3 = local1.dir2 + 1
    local1.dir4 = local1.dir3 + 1
    if local1.dir4 > 3 then
      local1.dir4 = local1.dir4 - 4
    end
    if local1.dir3 > 3 then
      local1.dir3 = local1.dir3 - 4
    end
    if local1.dir2 > 3 then
      local1.dir2 = local1.dir2 - 4
    end
    SetUnitDir(unit, local1.dir4)
    WaitFrame(6)
    SetUnitDir(unit, local1.dir3)
    WaitFrame(6)
    SetUnitDir(unit, local1.dir2)
    WaitFrame(6)
    SetUnitDir(unit, local1.dir)
  end

  local function TurnToUnit(unit, target) -- lines 1093-1123
    local1.x1, local1.y1, local1.z1 = GetUnitPos(unit)
    local1.x2, local1.y2, local1.z2 = GetUnitPos(target)
    if local1.z1 <= local1.z2 then
      if local1.x1 <= local1.x2 then
        SetUnitDir(unit, 1)
      else
        SetUnitDir(unit, 0)
      end
    elseif local1.x1 <= local1.x2 then
      SetUnitDir(unit, 2)
    else
      SetUnitDir(unit, 3)
    end
  end

  Fadeout(true, true, 0, 30)
  WaitFrame(15)
  DeleteAllEnemy()
  WaitFade()
  OnGameFlag(4001)
  OnGameFlag(4000)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  LoadMesData("d0418.msg")
  HideParty(1, true)
  HideParty(2, true)
  local1.HEROINE = LoadUnit(1, 66)
  local1.LICIRU = LoadUnit(4, 19)
  if GetJob(0) == 0 then
    OnGameFlag(2100)
  elseif GetJob(0) == 1 then
    OnGameFlag(2101)
  elseif GetJob(0) == 2 then
    OnGameFlag(2102)
  elseif GetJob(0) == 3 then
    OnGameFlag(2103)
  elseif GetJob(0) == 4 then
    OnGameFlag(2104)
  elseif GetJob(0) == 5 then
    OnGameFlag(2105)
  elseif GetJob(0) == 6 then
    OnGameFlag(2106)
  elseif GetJob(0) == 7 then
    OnGameFlag(2107)
  elseif GetJob(0) == 8 then
    OnGameFlag(2108)
  elseif GetJob(0) == 9 then
    OnGameFlag(2109)
  elseif GetJob(0) == 10 then
    OnGameFlag(2110)
  elseif GetJob(0) == 11 then
    OnGameFlag(2111)
  elseif GetJob(0) == 12 then
    OnGameFlag(2112)
  elseif GetJob(0) == 13 then
    OnGameFlag(2113)
  elseif GetJob(0) == 14 then
    OnGameFlag(2114)
  end
  if GetJob(local1.LICIRU) == 2 then
    OnGameFlag(2115)
  end
  local1.BOSS = LoadUnit(19, 70)
  SetUnitPos(local1.BOSS, 5.6, 0.0078, -4.8)
  SetEventMoveSpeedRate(local1.BOSS, 0.5)
  SetUnitPos(0, 5.3, 0.0078, -4.5)
  SetUnitPos(local1.HEROINE, 5.7, 0.0078, -3.775)
  SetUnitPos(local1.LICIRU, 5.13, 0.0078, -5)
  SetUnitMotion(0, 2)
  SetUnitMotion(local1.HEROINE, 2)
  SetUnitMotion(local1.LICIRU, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  TurnToUnit(0, local1.BOSS)
  TurnToUnit(local1.HEROINE, local1.BOSS)
  TurnToUnit(local1.LICIRU, local1.BOSS)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  EventCameraMode()
  local1.x, local1.y, local1.z = GetMidpoint(0, local1.BOSS)
  SetCameraPos(local1.x, local1.y, local1.z + -0.25)
  WaitTime(1)
  Fadein(true, false, 30)
  WaitFade()
  WaitTime(1)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveUnit(0, local1.x + 0.15, local1.y, local1.z - 0.1)
  WaitMoveUnit(0)
  SetUnitMotion(0, 4)
  SetUnitFixMotionFlag(0, false)
  WaitFrame(10)
  PlaySe(110)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSS)
  CreateEffect(local1.x, local1.y, local1.z, 2, 4)
  SetUnitMotion(local1.BOSS, 7)
  SetUnitFixMotionFlag(local1.BOSS, false)
  MoveCamera(20, 0.05, 0, -0.025, true)
  local1.cnt = 10
  while local1.cnt > 0 do
    local1.x = local1.x + 0.01
    local1.z = local1.z - 0.005
    SetUnitPos(local1.BOSS, local1.x, 0.0078, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  WaitTime(1)
  SetUnitMotion(local1.BOSS, 3)
  SetUnitFixMotionFlag(local1.BOSS, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSS)
  MoveCamera(20, 0.1, 0, 0.05, true)
  local1.cnt = 10
  while local1.cnt > 0 do
    local1.x = local1.x - 0.005
    local1.z = local1.z + 0.005
    SetUnitPos(local1.BOSS, local1.x, 0.0078, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  MoveCamera(30, -0.125, 0, 0.125, true)
  PlaySe(68)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  local1.cnt = 10
  while local1.cnt > 0 do
    local1.x = local1.x - 0.025
    local1.z = local1.z + 0.025
    SetUnitPos(0, local1.x, 0.0078, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  WaitTime(1)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSS)
  local1.magicA = CreateEffect(local1.x, local1.y + 0.01, local1.z + 0.1, 2, 23, false, 1.5)
  PlaySe(514)
  WaitTime(0.5)
  JumpUnit(local1.BOSS, 1.5)
  PlaySe(89)
  CreateEffect(local1.x, local1.y, local1.z, 2, 88, false, 2)
  DeleteEffect(local1.magicA)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  local1.magicB = CreateEffect(local1.x, local1.y + 0.01, local1.z, 2, 72)
  PlaySe(145)
  WaitFrame(10)
  SetUnitMotion(0, 7)
  SetUnitFixMotionFlag(0, false)
  PlaySe(30)
  WaitFrame(10)
  PlaySe(30)
  WaitFrame(10)
  PlaySe(30)
  WaitFrame(10)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  WaitTime(0.5)
  StartAutoEmotion(0, 15, 1)
  local1.x, local1.y, local1.z = GetMidpoint(0, local1.HEROINE)
  MoveCamera(20, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitFrame(10)
  DeleteEffect(local1.magicA)
  WaitFrame(10)
  SetUnitMotion(local1.HEROINE, 6)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  WaitFrame(15)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  CreateEffect(local1.x, local1.y + 0.01, local1.z, 2, 163)
  PlaySe(180)
  WaitTime(0.5)
  SetUnitMotion(local1.HEROINE, 2)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  TurnToUnit(0, local1.HEROINE)
  WaitTime(0.5)
  StartAutoEmotion(0, 2, 1)
  WaitTime(0.5)
  TurnToUnit(local1.BOSS, local1.HEROINE)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSS)
  MoveCamera(20, local1.x, local1.y, local1.z + -0.25 + 0.2)
  WaitMoveCamera()
  WaitTime(0.5)
  StartAutoEmotion(local1.BOSS, 7, 1, 115)
  PlaySe(41)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetMidpoint(local1.BOSS, local1.HEROINE)
  MoveCamera(20, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  StartAutoEmotion(local1.HEROINE, 5, 1)
  PlaySe(55)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  local1.magicA = CreateEffect(local1.x, local1.y + 0.01, local1.z, 2, 23)
  PlaySe(514)
  WaitTime(0.5)
  SetUnitMotion(local1.LICIRU, 6)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  MoveCamera(40, 0, 0, 0.15, true)
  MoveUnit(local1.BOSS, 0.01, 0, 0.3, true)
  WaitTime(0.5)
  SetUnitMotion(local1.LICIRU, 2)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  DeleteEffect(local1.magicA)
  WaitMoveUnit(local1.BOSS)
  local1.se_fw = PlaySe(131)
  local1.fw1 = CreateEffect(5.6, 0.0078, -4.08, 2, 2)
  local1.fw2 = CreateEffect(5.7, 0.0078, -4.18, 2, 2)
  local1.fw3 = CreateEffect(5.8, 0.0078, -4.28, 2, 2)
  WaitTime(0.5)
  StartAutoEmotion(local1.BOSS, 0, 1, 120)
  StartAutoEmotion(local1.HEROINE, 0, 1)
  PlaySe(41)
  WaitTime(0.5)
  TurnToUnit(local1.BOSS, local1.LICIRU)
  local1.x, local1.y, local1.z = GetMidpoint(local1.LICIRU, local1.BOSS)
  MoveCamera(20, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  StartAutoEmotion(local1.BOSS, 7, 1, 120)
  WaitTime(0.5)
  SetUnitMotion(local1.LICIRU, 1)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  local1.magicA = CreateEffect(local1.x, local1.y + 0.01, local1.z, 2, 23, true)
  PlaySe(514)
  MoveUnit(local1.BOSS, -0.15, 0, -0.3, true)
  MoveCamera(30, -0.075, 0, -0.15, true)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveUnit(0, local1.x + 0.15, local1.y, local1.z - 0.1)
  TurnToUnit(0, local1.BOSS)
  WaitMoveUnit(local1.BOSS)
  WaitMoveUnit(0)
  SetUnitMotion(0, 4)
  SetUnitFixMotionFlag(0, false)
  WaitFrame(10)
  PlaySe(110)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSS)
  CreateEffect(local1.x, local1.y, local1.z, 2, 4)
  SetUnitMotion(local1.BOSS, 7)
  SetUnitFixMotionFlag(local1.BOSS, false)
  MoveCamera(20, 0.1, 0, -0.05, true)
  TurnToUnit(local1.BOSS, 0)
  local1.cnt = 10
  while local1.cnt > 0 do
    local1.x = local1.x + 0.02
    local1.z = local1.z - 0.01
    SetUnitPos(local1.BOSS, local1.x, 0.0078, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  WaitTime(0.25)
  DeleteEffect(local1.fw1)
  DeleteEffect(local1.fw2)
  DeleteEffect(local1.fw3)
  WaitTime(0.25)
  TurnToUnit(0, local1.LICIRU)
  WaitTime(0.25)
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetUnitMotion(local1.LICIRU, 6)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  WaitTime(0.3)
  DeleteEffect(local1.magicA)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSS)
  CreateEffect(local1.x, local1.y, local1.z + 0.1, 2, 56)
  PlaySe(135)
  WaitTime(0.25)
  SetUnitMotion(local1.LICIRU, 2)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  TurnToUnit(0, local1.BOSS)
  WaitTime(0.25)
  Fadeout(true, false, 1, 1)
  WaitFrame(2)
  Fadein(true, false, 1)
  SetUnitMotion(local1.BOSS, 7)
  SetUnitFixMotionFlag(local1.BOSS, false)
  PlaySe(30)
  WaitFrame(10)
  PlaySe(30)
  WaitFrame(10)
  PlaySe(30)
  WaitFrame(10)
  Fadeout(true, false, 1, 1)
  WaitFrame(2)
  Fadein(true, false, 1)
  SetUnitMotion(local1.BOSS, 7)
  SetUnitFixMotionFlag(local1.BOSS, false)
  PlaySe(30)
  WaitFrame(10)
  PlaySe(30)
  WaitFrame(10)
  PlaySe(30)
  WaitFrame(10)
  Fadeout(true, false, 1, 1)
  WaitFrame(2)
  Fadein(true, false, 1)
  SetUnitMotion(local1.BOSS, 7)
  SetUnitFixMotionFlag(local1.BOSS, false)
  PlaySe(30)
  WaitFrame(10)
  PlaySe(30)
  WaitFrame(10)
  PlaySe(30)
  WaitFrame(10)
  SetUnitMotion(local1.BOSS, 8)
  SetUnitFixMotionFlag(local1.BOSS, false)
  PlaySe(30)
  WaitFrame(12)
  WaitTime(0.8)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSS)
  PlaySe(80)
  CreateEffect(local1.x, local1.y, local1.z, 2, 88, false, 2)
  SetUnitPos(local1.BOSS, local1.x, local1.y + 0.13, local1.z)
  WaitTime(0.7)
  StartAutoEmotion(local1.LICIRU, 0, 1)
  StartAutoEmotion(0, 0, 1)
  PlaySe(41)
  WaitTime(2.5)
  SetBgmVolume(64, 120)
  StartAutoEmotion(local1.LICIRU, 10, 1.5)
  WaitTime(0.5)
  SetUnitMotion(local1.LICIRU, 1)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  WaitTime(1.5)
  local1.x, local1.y, local1.z = GetMidpoint(0, local1.LICIRU)
  MoveCamera(60, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(2)
  SetBgmVolume(30, 60)
  WaitTime(0.5)
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.HEROINE, 1)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  PlayBgm(4)
  WaitTime(0.5)
  SetMes(4)
  SetUnitAlpha(local1.BOSS, 0, 1)
  WaitTime(1)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSS)
  local1.eff = CreateEffect(local1.x - 0.1, local1.y + 0.05, local1.z + 0.2, 2, 235)
  PlaySe(62)
  UnloadUnit(local1.BOSS)
  WaitTime(1)
  StartAutoEmotion(0, 0, 1)
  StartAutoEmotion(local1.LICIRU, 0, 1)
  StartAutoEmotion(local1.HEROINE, 0, 1)
  PlaySe(41)
  WaitTime(0.5)
  MoveUnit(0, 0.3, 0, -0.1, true)
  MoveCamera(30, 0.2, 0, 0.1, true)
  WaitMoveUnit(0)
  WaitTime(1)
  SetMes(5)
  WaitTime(0.5)
  MoveCamera(30, 0.2, 0, 0.1, true)
  SetEventMoveSpeedRate(local1.LICIRU, 0.5)
  SetEventMoveSpeedRate(local1.HEROINE, 0.5)
  MoveUnit(local1.LICIRU, 0.25, 0, 0.2, true)
  MoveUnit(local1.HEROINE, 0.15, 0, -0.5, true)
  WaitMoveUnit(local1.HEROINE)
  SetUnitDir(id1, 2)
  TurnToUnit(local1.HEROINE, 0)
  WaitTime(0.5)
  PlaySe(4, 127)
  SetMes(6)
  WaitTime(0.5)
  StartAutoEmotion(0, 2, 1)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  StopBgm(60)
  SetMes(8)
  WaitTime(0.5)
  TurnToUnit(0, local1.LICIRU)
  StartAutoEmotion(0, 1, 1)
  PlaySe(54)
  WaitTime(0.5)
  PlayBgm(21)
  SetMes(9)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetMidpoint(0, local1.LICIRU)
  MoveCamera(20, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  JumpUnit(local1.LICIRU, 0.6)
  JumpUnit(local1.LICIRU, 0.6)
  JumpUnit(local1.LICIRU, 0.6)
  StartAutoEmotion(local1.LICIRU, 22, 2)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  StartAutoEmotion(0, 17, 1)
  PlaySe(53)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  MoveCamera(20, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  CharCameraMode(local1.LICIRU)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.LICIRU, 0.25)
  MoveUnit(local1.LICIRU, -0.15, 0, -0.15, true)
  WaitMoveUnit(local1.LICIRU)
  WaitTime(1)
  SetUnitMotion(local1.LICIRU, 9)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  WaitTime(1)
  StartEmotion(local1.LICIRU, 24, 70)
  WaitTime(1)
  SetMes(13)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetMidpoint(0, local1.LICIRU)
  MoveCamera(40, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(1)
  SetMes(14)
  WaitTime(1)
  Fadeout(true, false, 0, 120)
  WaitFade()
  EndEmotion(local1.LICIRU)
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.HEROINE)
  HideParty(1, false)
  HideParty(2, false)
  UnloadMesData()
  PartyIn(0, 0)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera)
  AddGuildFame(150)
  OffGameFlag(4004)
  OffGameFlag(4001)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  ChangeScript("/script/event/evt_0419.lbn")
  do return end
  Fadein(true, false, 120)
  WaitFade()
end
