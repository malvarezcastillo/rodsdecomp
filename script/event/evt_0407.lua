do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 999-1055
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

  local function GetMidpoint(unit1, unit2) -- lines 1059-1071
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function JumpUnit(unit, height) -- lines 1075-1097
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

  Fadeout(true, true, 0, 60)
  WaitFrame(30)
  DeleteAllEnemy()
  WaitFade()
  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  HideParty(0, true)
  HideParty(1, true)
  HideParty(2, true)
  local1.UNITHERO = LoadUnit(0, 0, 0)
  local1.LICIRU = LoadUnit(4, 19)
  local1.RAKUDA = LoadUnit(20, 43)
  local1.SHOUNIN = LoadUnit(20, 12)
  local1.VISERUK = LoadUnit(3, 5, 0)
  local1.HEROINE = LoadUnit(20, 66)
  local1.SANDMAN1 = LoadUnit(19, 89)
  local1.SANDMAN2 = LoadUnit(19, 89)
  local1.SANDMAN5 = LoadUnit(19, 89)
  RegistEnemyAnnihilationScript("/script/event/evt_0408.lbn")
  UnloadParts(local1.UNITHERO, 4)
  UnloadParts(local1.UNITHERO, 3)
  UnloadParts(local1.UNITHERO, 2)
  UnloadParts(local1.VISERUK, 4)
  UnloadParts(local1.VISERUK, 3)
  UnloadParts(local1.VISERUK, 2)
  SetUnitPos(local1.SANDMAN1, 0.2, 0.5078, 13.78)
  SetUnitPos(local1.SANDMAN2, 0.39, 0.5078, 12.85)
  SetUnitPos(local1.SANDMAN5, 1.5, 0.5078, 14.08)
  SetUnitPos(local1.LICIRU, 0.77, 0.5078, 13.36)
  SetUnitPos(local1.RAKUDA, 1.08, 0.5078, 12.4)
  SetUnitPos(local1.SHOUNIN, 1.47, 0.5078, 12.75)
  SetUnitPos(local1.UNITHERO, -1.33, 0.5078, 15.06)
  SetUnitPos(local1.VISERUK, -1.13, 0.5078, 14.66)
  SetUnitPos(local1.HEROINE, -1.43, 0.5078, 14.86)
  SetEventMoveSpeedRate(local1.UNITHERO, 0.7)
  SetEventMoveSpeedRate(local1.VISERUK, 0.7)
  SetEventMoveSpeedRate(local1.HEROINE, 0.7)
  SetUnitDir(local1.SANDMAN1, 2)
  SetUnitDir(local1.SANDMAN2, 1)
  SetUnitDir(local1.SANDMAN5, 3)
  SetUnitDir(local1.LICIRU, 1)
  SetUnitDir(local1.RAKUDA, 0)
  SetUnitDir(local1.SHOUNIN, 0)
  SetUnitDir(local1.UNITHERO, 2)
  SetUnitDir(local1.VISERUK, 2)
  SetUnitDir(local1.HEROINE, 2)
  local1.x, local1.y, local1.z = GetUnitPos(local1.UNITHERO)
  EventCameraMode()
  SetCameraPos(local1.x + 0.45, local1.y, local1.z + -0.25 - 0.5)
  LoadMesData("d0407.msg")
  WaitTime(0.5)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", local1.UNITHERO)
  Fadein(true, false, 30)
  MoveUnit(local1.UNITHERO, 0.5, 0, -0.5, true)
  MoveUnit(local1.VISERUK, 0.5, 0, -0.5, true)
  MoveUnit(local1.HEROINE, 0.4, 0, -0.5, true)
  WaitFade()
  WaitMoveUnit(local1.VISERUK)
  local1.x, local1.y, local1.z = GetUnitPos(local1.VISERUK)
  SetEventMoveSpeedRate(local1.UNITHERO, 1.25)
  SetEventMoveSpeedRate(local1.VISERUK, 1.25)
  SetEventMoveSpeedRate(local1.HEROINE, 1.25)
  StartEmotion(local1.SHOUNIN, 15, 96, false)
  WaitTime(0.5)
  MoveCamera(15, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.3)
  StopBgm(60)
  StartAutoEmotion(local1.VISERUK, 0, 1)
  PlaySe(41)
  WaitTime(0.3)
  SetMes(0)
  MoveCamera(30, 0.87, 0.5078, 13.009)
  WaitMoveCamera()
  WaitTime(0.35)
  MoveUnit(local1.SANDMAN5, -0.3, 0, -0.3, true)
  WaitTime(0.15)
  MoveUnit(local1.SANDMAN2, 0.25, 0, -0.1, true)
  PlayBgm(22)
  local1.magicA = CreateEffect(0.77, 0.5078, 13.36, 2, 23)
  local1.magicB = CreateEffect(1.1, 0.6078, 13.78, 2, 3, false, 0.5)
  PlaySe(514)
  WaitTime(0.3)
  SetUnitMotion(local1.LICIRU, 6)
  WaitUnitMotion(local1.LICIRU)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  DeleteEffect(local1.magicA)
  local1.se_fw = PlaySe(131)
  local1.fw1 = CreateEffect(1, 0.6078, 13.88, 2, 2)
  local1.fw2 = CreateEffect(1.1, 0.6078, 13.78, 2, 2)
  local1.fw3 = CreateEffect(1.2, 0.6078, 13.68, 2, 2)
  CreateEffect(1.2, 0.6078, 13.78, 2, 49)
  SetUnitMotion(local1.SANDMAN5, 7)
  SetUnitFixMotionFlag(local1.SANDMAN5, false)
  WaitFrame(10)
  CreateEffect(1.2, 0.6078, 13.78, 2, 49)
  WaitFrame(10)
  CreateEffect(1.2, 0.6078, 13.78, 2, 49)
  SetUnitMotion(local1.SANDMAN5, 7)
  SetUnitFixMotionFlag(local1.SANDMAN5, false)
  WaitTime(1)
  local1.magicA = CreateEffect(0.77, 0.5078, 13.36, 2, 23)
  PlaySe(514)
  local1.x, local1.y, local1.z = GetUnitPos(local1.SANDMAN5)
  WaitTime(0.5)
  MoveUnit(local1.SANDMAN2, 0.25, 0, -0.1, true)
  SetUnitMotion(local1.LICIRU, 6)
  WaitUnitMotion(local1.LICIRU)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  DeleteEffect(local1.magicA)
  DeleteEffect(local1.magicB)
  CreateEffect(1.2, 0.6078, 13.78, 2, 50)
  WaitFrame(10)
  CreateEffect(1.2, 0.6078, 13.78, 2, 50)
  WaitFrame(10)
  CreateEffect(1.2, 0.6078, 13.78, 2, 50)
  PlaySe(30)
  CreateEffect(1.2, 0.6078, 13.78, 2, 49)
  WaitFrame(10)
  PlaySe(30)
  CreateEffect(1.2, 0.6078, 13.78, 2, 49)
  SetUnitMotion(local1.SANDMAN5, 7)
  SetUnitFixMotionFlag(local1.SANDMAN5, false)
  WaitFrame(10)
  PlaySe(30)
  CreateEffect(1.2, 0.6078, -13.78, 2, 49)
  SetUnitMotion(local1.SANDMAN5, 8)
  SetUnitFixMotionFlag(local1.SANDMAN5, false)
  WaitTime(0.5)
  DeleteEffect(local1.fw1)
  DeleteEffect(local1.fw2)
  DeleteEffect(local1.fw3)
  StopSe(local1.se_fw)
  SetUnitDir(local1.LICIRU, 2)
  WaitTime(0.7)
  local1.x, local1.y, local1.z = GetUnitPos(local1.SANDMAN2)
  local1.magicA = CreateEffect(0.77, 0.5078, 13.36, 2, 23)
  local1.magicB = CreateEffect(local1.x, local1.y, local1.z, 2, 3, true, 0.5)
  StopSe(se_fw)
  PlaySe(514)
  MoveUnit(local1.SANDMAN1, 0.6, 0.5078, 13.37)
  WaitTime(0.7)
  SetUnitDir(local1.LICIRU, 0)
  StartAutoEmotion(local1.LICIRU, 0, 1)
  PlaySe(41)
  WaitMoveUnit(local1.SANDMAN1)
  SetUnitMotion(local1.SANDMAN1, 3)
  WaitTime(0.4)
  SetUnitFixMotionFlag(local1.SANDMAN1, false)
  SetBgmVolume(0, 120)
  CreateEffect(0.77, 0.6078, 13.36, 2, 5)
  DeleteEffect(local1.magicA)
  DeleteEffect(local1.magicB)
  PlaySe(28)
  SetUnitMotion(local1.LICIRU, 7)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  local1.frm = 20
  local1.x00, local1.y00, local1.z00 = GetUnitPos(local1.LICIRU)
  local1.x01, local1.y01, local1.z01 = 0.97, 0.5078, 13.16
  while local1.frm > 0 do
    local1.r = (20 - local1.frm) / 20
    local1.x0 = local1.x00 + (local1.x01 - local1.x00) * local1.r
    local1.y0 = local1.y00 + (local1.y01 - local1.y00) * local1.r
    local1.z0 = local1.z00 + (local1.z01 - local1.z00) * local1.r
    SetUnitPos(local1.LICIRU, local1.x0, local1.y0, local1.z0)
    local1.frm = local1.frm - VPF()
    Pass()
  end
  WaitTime(0.1)
  MoveCamera(10, 0.3, 0, -0.3, true)
  SetUnitMotion(local1.LICIRU, 8)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  WaitTime(1)
  StartEmotion(local1.LICIRU, 41, 60, false, -20)
  WaitTime(0.5)
  JumpUnit(local1.SANDMAN2, 0.2)
  WaitTime(0.5)
  JumpUnit(local1.SANDMAN2, 0.2)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.UNITHERO)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25 - 0.1)
  WaitFrame(15)
  EndEmotion(local1.SHOUNIN)
  EndEmotion(local1.LICIRU)
  StopBgm(60)
  WaitMoveCamera()
  StartAutoEmotion(local1.UNITHERO, 0, 1)
  StartAutoEmotion(local1.HEROINE, 0, 1)
  StartAutoEmotion(local1.VISERUK, 0, 1)
  PlaySe(41)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.UNITHERO)
  PlayBgm(27)
  SetMes(1)
  WaitTime(0.5)
  MoveUnit(local1.UNITHERO, 0.7, 0, -0.7, true)
  MoveUnit(local1.HEROINE, 0.7, 0, -0.7, true)
  MoveUnit(local1.VISERUK, 0.7, 0, -0.7, true)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.UNITHERO)
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.RAKUDA)
  UnloadUnit(local1.SHOUNIN)
  UnloadUnit(local1.SANDMAN5)
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.VISERUK)
  HideParty(0, false)
  HideParty(1, false)
  HideParty(2, false)
  local1.SANDMAN3 = LoadUnit(19, 89)
  local1.SANDMAN4 = LoadUnit(19, 89)
  SetUnitPos(0, local1.x, local1.y, local1.z)
  SetUnitPos(local1.SANDMAN3, 0, 0.5078, 15.5)
  SetUnitPos(local1.SANDMAN4, 1, 0.5078, 15)
  SetUnitDir(local1.SANDMAN3, 2)
  SetUnitDir(local1.SANDMAN4, 2)
  UnloadMesData()
  local1.dir = GetUnitDir(0)
  PartyIn(0, 0)
  SetUnitDir(0, local1.dir)
  PlacePartyNearHero()
  SetFieldBgmNo(27)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera)
  OnGameFlag(13)
  OffGameFlag(300)
  OffGameFlag(301)
  OffGameFlag(302)
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
