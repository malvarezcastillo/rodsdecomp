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

  SetBgmVolume(0, 120)
  Fadeout(true, true, 0, 60)
  WaitFrame(30)
  DeleteAllEnemy()
  WaitFade()
  OnGameFlag(4001)
  OnGameFlag(4000)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  HideParty(0, true)
  HideParty(1, true)
  HideParty(2, true)
  SetLoadUnitExtraFlag(true)
  local1.UNITHERO = LoadUnit(0, 1, 0)
  SetLoadUnitExtraFlag(false)
  local1.LICIRU = LoadUnit(4, 19)
  local1.RAKUDA = LoadUnit(20, 43)
  local1.SHOUNIN = LoadUnit(20, 12)
  local1.VISERUK = LoadUnit(3, 5, 0)
  local1.HEROINE = LoadUnit(20, 66)
  UnloadParts(local1.UNITHERO, 4)
  UnloadParts(local1.UNITHERO, 3)
  UnloadParts(local1.UNITHERO, 2)
  UnloadParts(local1.VISERUK, 4)
  UnloadParts(local1.VISERUK, 3)
  UnloadParts(local1.VISERUK, 2)
  SetUnitPos(local1.UNITHERO, 0.22, 0.5078, 13.9)
  SetUnitPos(local1.HEROINE, 0.15, 0.5078, 13.25)
  SetUnitPos(local1.VISERUK, 0.35, 0.5078, 13.5)
  SetUnitPos(local1.LICIRU, 2.23, 0.5078, 13.9)
  SetUnitPos(local1.RAKUDA, 2.4, 0.5078, 13.2)
  SetUnitPos(local1.SHOUNIN, 2.05, 0.5078, 13.6)

  local function GetMidpoint(unit1, unit2) -- lines 1163-1175
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function TurnToUnit(unit, target) -- lines 1177-1207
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

  local function JumpUnit(unit, height) -- lines 1209-1231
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

  local1.x, local1.y, local1.z = GetMidpoint(local1.VISERUK, local1.SHOUNIN)
  SetUnitMotion(local1.LICIRU, 8)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  WaitTime(0.5)
  SetUnitDir(local1.UNITHERO, 1)
  SetUnitDir(local1.HEROINE, 1)
  SetUnitDir(local1.VISERUK, 1)
  SetUnitDir(local1.LICIRU, 0)
  SetUnitDir(local1.RAKUDA, 0)
  SetUnitDir(local1.SHOUNIN, 3)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", local1.UNITHERO)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ローブ姿の少女", "Girl in Robe　", "Girl in Robe　", local1.LICIRU, 80)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  RegistTalkInfoL("商人", "Merchant　", "Merchant　", local1.SHOUNIN)
  StartEmotion(local1.LICIRU, 12, 60, false, -20)
  EventCameraMode()
  local1.x, local1.y, local1.z = GetUnitPos(local1.SHOUNIN)
  SetCameraPos(local1.x - 0.2, local1.y, local1.z + -0.25)
  LoadMesData("d0408.msg")
  SetEventMoveSpeedRate(local1.UNITHERO, 0.5)
  SetEventMoveSpeedRate(local1.HEROINE, 0.5)
  SetEventMoveSpeedRate(local1.VISERUK, 0.5)
  WaitTime(0.5)
  Fadein(true, false, 120)
  MoveUnit(local1.UNITHERO, 1.2, 0, 0, true)
  MoveUnit(local1.HEROINE, 1.2, 0, 0, true)
  MoveUnit(local1.VISERUK, 1.2, 0, 0, true)
  WaitTime(0.5)
  PlayBgm(13)
  WaitFade()
  WaitTime(0.5)
  StartAutoEmotion(local1.SHOUNIN, 0, 1)
  PlaySe(41)
  JumpUnit(local1.SHOUNIN, 0.7)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.2)
  MoveUnit(local1.VISERUK, 0.14, 0, 0, true)
  WaitMoveUnit(local1.VISERUK)
  WaitTime(0.5)
  SetUnitDir(local1.VISERUK, 2)
  MoveCamera(20, 0.4, 0, -0.35, true)
  WaitTime(1)
  SetUnitDir(local1.VISERUK, 1)
  MoveCamera(50, 0, 0, 0.8, true)
  WaitTime(1.2)
  MoveCamera(20, -0.4, 0, -0.35, true)
  WaitTime(1)
  SetMes(1)
  WaitTime(0.5)
  SetUnitDir(local1.SHOUNIN, 1)
  WaitTime(0.5)
  StartAutoEmotion(local1.SHOUNIN, 5, 1)
  PlaySe(55)
  WaitTime(1)
  SetUnitDir(local1.SHOUNIN, 0)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  local1.x, local1.y, local1.z = GetMidpoint(local1.UNITHERO, local1.SHOUNIN)
  MoveCamera(15, local1.x, local1.y, local1.z + -0.25)
  WaitTime(0.5)
  StartAutoEmotion(local1.UNITHERO, 1, 1)
  PlaySe(54)
  WaitTime(0.5)
  MoveUnit(local1.UNITHERO, 0.18, 0, 0, true)
  WaitMoveUnit(local1.UNITHERO)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetUnitDir(local1.SHOUNIN, 1)
  local1.x, local1.y, local1.z = GetMidpoint(local1.SHOUNIN, local1.LICIRU)
  MoveCamera(20, local1.x, local1.y, local1.z + -0.25)
  EndEmotion(local1.LICIRU)
  WaitTime(1)
  SetMes(5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  MoveCamera(15, local1.x, local1.y, local1.z + -0.25)
  WaitTime(1.5)
  SetUnitMotion(local1.LICIRU, 9)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  SetUnitDir(local1.LICIRU, 1)
  SetMes(6)
  SetBgmVolume(0, 120)
  WaitTime(0.5)
  ClearTalkInfoL("ローブ姿の少女", "Girl in Robe　", "Girl in Robe　")
  RegistTalkInfoL("ローブ姿の少女", "Girl in Robe　", "Girl in Robe　", local1.LICIRU)
  SetUnitMotion(local1.LICIRU, 1)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  WaitTime(0.5)
  SetUnitDir(local1.LICIRU, 0)
  WaitTime(0.5)
  PlayBgm(18)
  CharCameraMode(local1.LICIRU)
  MoveUnit(local1.LICIRU, -0.39, 0, 0, true)
  WaitMoveUnit(local1.LICIRU)
  SetUnitDir(local1.SHOUNIN, 0)
  EventCameraMode()
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  SetCameraPos(local1.x, local1.y, local1.z + -0.25)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  JumpUnit(local1.LICIRU, 0.5)
  SetUnitDir(local1.LICIRU, 3)
  WaitFrame(6)
  SetUnitDir(local1.LICIRU, 2)
  WaitFrame(6)
  SetUnitDir(local1.LICIRU, 1)
  WaitFrame(6)
  SetUnitDir(local1.LICIRU, 0)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  StartAutoEmotion(local1.LICIRU, 18, 1)
  local1.x, local1.y, local1.z = GetMidpoint(local1.UNITHERO, local1.LICIRU)
  MoveCamera(15, local1.x, local1.y, local1.z + -0.25)
  WaitTime(1)
  SetMes(9)
  WaitTime(0.5)
  SetUnitDir(local1.LICIRU, 3)
  WaitFrame(6)
  SetUnitDir(local1.LICIRU, 2)
  WaitFrame(6)
  SetUnitDir(local1.LICIRU, 1)
  WaitFrame(6)
  SetUnitDir(local1.LICIRU, 0)
  WaitTime(0.5)
  SetMes(10)
  StartEmotion(local1.LICIRU, 17)
  PlaySe(53)
  WaitTime(2)
  EndEmotion(local1.LICIRU)
  StartEmotion(local1.UNITHERO, 10)
  WaitTime(1.5)
  EndEmotion(local1.UNITHERO)
  WaitTime(0.5)
  SetMes(11)
  StartAutoEmotion(local1.LICIRU, 30, 1)
  PlaySe(41)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  StartAutoEmotion(local1.UNITHERO, 5, 1)
  PlaySe(55)
  local1.frm = 40
  local1.x00, local1.y00, local1.z00 = GetUnitPos(local1.UNITHERO)
  local1.x01, local1.y01, local1.z01 = GetUnitPos(local1.UNITHERO)
  local1.x01 = local1.x01 - 0.1
  while local1.frm > 0 do
    local1.r = (40 - local1.frm) / 40 / 4
    local1.x0 = local1.x00 + (local1.x01 - local1.x00) * local1.r
    local1.y0 = local1.y00 + (local1.y01 - local1.y00) * local1.r
    local1.z0 = local1.z00 + (local1.z01 - local1.z00) * local1.r
    SetUnitPos(local1.UNITHERO, local1.x0, local1.y0, local1.z0)
    local1.frm = local1.frm - VPF()
    Pass()
  end
  WaitTime(0.5)
  local1.frm = 40
  local1.x00, local1.y00, local1.z00 = GetUnitPos(local1.UNITHERO)
  local1.x01, local1.y01, local1.z01 = GetUnitPos(local1.UNITHERO)
  local1.x01 = local1.x01 - 0.1
  while local1.frm > 0 do
    local1.r = (40 - local1.frm) / 40 / 4
    local1.x0 = local1.x00 + (local1.x01 - local1.x00) * local1.r
    local1.y0 = local1.y00 + (local1.y01 - local1.y00) * local1.r
    local1.z0 = local1.z00 + (local1.z01 - local1.z00) * local1.r
    SetUnitPos(local1.UNITHERO, local1.x0, local1.y0, local1.z0)
    local1.frm = local1.frm - VPF()
    Pass()
  end
  SetMes(13)
  WaitTime(0.5)
  MoveUnit(local1.LICIRU, -0.15, 0, 0, true)
  WaitMoveUnit(local1.LICIRU)
  WaitTime(0.5)
  SetMes(14)
  WaitTime(0.5)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetMidpoint(local1.UNITHERO, local1.LICIRU)
  MoveCamera(15, local1.x, local1.y, local1.z + -0.25)
  WaitTime(0.5)
  SetUnitDir(local1.UNITHERO, 1)
  WaitTime(1.5)
  SetMes(15)
  WaitTime(0.5)
  StartAutoEmotion(local1.LICIRU, 19, 2)
  PlaySe(52)
  JumpUnit(local1.LICIRU, 1)
  WaitTime(0.5)
  SetMes(16)
  StartAutoEmotion(local1.UNITHERO, 5, 1)
  PlaySe(55)
  WaitTime(0.5)
  SetMes(17)
  WaitTime(0.25)
  JumpUnit(local1.LICIRU, 0.3)
  WaitTime(0.25)
  SetMes(18)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetMidpoint(local1.VISERUK, local1.LICIRU)
  MoveCamera(15, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  StartEmotion(local1.VISERUK, 5)
  PlaySe(55)
  WaitTime(1)
  EndEmotion(local1.VISERUK)
  WaitTime(0.5)
  SetMes(19)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetMidpoint(local1.SHOUNIN, local1.LICIRU)
  MoveCamera(15, local1.x, local1.y, local1.z + -0.25)
  SetUnitDir(local1.LICIRU, 3)
  StartEmotion(local1.LICIRU, 23)
  PlaySe(53)
  WaitTime(1)
  SetUnitDir(local1.LICIRU, 2)
  WaitTime(0.5)
  SetMes(20)
  WaitTime(0.5)
  SetMes(21)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.UNITHERO)
  MoveCamera(20, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  CharCameraMode(local1.UNITHERO)
  WaitTime(0.5)
  MoveUnit(local1.UNITHERO, -0.15, 0, 0, true)
  WaitMoveUnit(local1.UNITHERO)
  WaitTime(0.5)
  EventCameraMode()
  local1.x, local1.y, local1.z = GetUnitPos(local1.UNITHERO)
  SetCameraPos(local1.x, local1.y, local1.z + -0.25)
  WaitTime(0.5)
  SetMes(22)
  EndEmotion(local1.LICIRU)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetMidpoint(local1.UNITHERO, local1.LICIRU)
  MoveCamera(20, local1.x, local1.y, local1.z + -0.25)
  WaitTime(0.5)
  SetUnitDir(local1.LICIRU, 0)
  WaitTime(0.5)
  StartAutoEmotion(local1.LICIRU, 30, 1)
  PlaySe(41)
  WaitTime(0.5)
  SetMes(23)
  StartEmotion(local1.UNITHERO, 10)
  WaitTime(0.5)
  SetMes(24)
  EndEmotion(local1.UNITHERO)
  StartAutoEmotion(local1.LICIRU, 30, 1)
  PlaySe(41)
  WaitTime(1)
  local1.x, local1.y, local1.z = GetMidpoint(local1.SHOUNIN, local1.LICIRU)
  MoveCamera(20, local1.x, local1.y, local1.z + -0.25)
  WaitTime(0.5)
  SetUnitDir(local1.LICIRU, 2)
  WaitTime(0.5)
  SetMes(25)
  WaitTime(0.25)
  SetUnitDir(local1.UNITHERO, 2)
  WaitTime(0.25)
  SetMes(26)
  local1.x, local1.y, local1.z = GetMidpoint(local1.SHOUNIN, local1.VISERUK)
  MoveCamera(15, local1.x, local1.y, local1.z + -0.25)
  WaitTime(0.5)
  SetMes(27)
  WaitTime(0.5)
  SetUnitDir(local1.LICIRU, 3)
  WaitTime(0.5)
  SetMes(28)
  WaitTime(0.5)
  SetUnitDir(local1.LICIRU, 2)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.RAKUDA)
  UnloadUnit(local1.SHOUNIN)
  local1.x, local1.y, local1.z = GetMidpoint(local1.VISERUK, local1.HEROINE)
  SetCameraPos(local1.x, local1.y, local1.z + -0.25)
  TurnToUnit(local1.UNITHERO, local1.VISERUK)
  TurnToUnit(local1.VISERUK, local1.UNITHERO)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(0.5)
  SetMes(29)
  WaitTime(0.5)
  SetMes(30)
  WaitTime(0.5)
  SetMes(31)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.UNITHERO)
  MoveCamera(20, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitDir(local1.UNITHERO, 0)
  WaitTime(0.5)
  SetMes(32)
  WaitTime(0.5)
  MoveUnit(local1.UNITHERO, -1, 0, 0.3, true)
  MoveUnit(local1.VISERUK, -1, 0, 0.3, true)
  WaitTime(0.3)
  MoveUnit(local1.HEROINE, -1, 0, 0.3, true)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  SetBgmVolume(0, 120)
  WaitFade()
  SetBgmVolume(0, 120)
  UnloadUnit(local1.UNITHERO)
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.VISERUK)
  HideParty(0, false)
  HideParty(1, false)
  HideParty(2, false)
  SetGameProgress(405)
  SetMainQuestID(25)
  UnloadMesData()
  local1.dir = GetUnitDir(0)
  PartyIn(0, 0)
  SetUnitDir(0, local1.dir)
  PlacePartyNearHero()
  SetFieldBgmNo(5)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera)
  OffGameFlag(4004)
  OffGameFlag(4001)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  PlayBgm(5)
  Fadein(true, true, 60)
  WaitFade()
end
