do
  local local1 = {}
  local local2, local3, local4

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

  local function GetMidpoint(unit1, unit2) -- lines 1065-1077
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.a = (local1.a + local1.aa) / 2
    local1.b = (local1.b + local1.bb) / 2
    local1.c = (local1.c + local1.cc) / 2
    return local1.a, local1.b, local1.c
  end

  local function JumpUnit(unit, height) -- lines 1081-1103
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
    local1.x, local1.y, local1.z = GetUnitOffset(unit)
    while local1.cnt < 22 do
      local1.py = local1.py + local1.t[local1.cnt] * 0.5 * height
      SetUnitOffset(unit, local1.x, local1.y + local1.py, local1.z)
      local1.cnt = local1.cnt + 1
      WaitFrame(1)
    end
  end

  local function local8(arg5, arg6) -- lines 1105-1135
    local1.x, local1.y, local1.z = GetUnitPos(arg5)
    local1.x2, local1.y, local1.z2 = GetUnitPos(arg6)
    if local1.z <= local1.z2 then
      if local1.x <= local1.x2 then
        SetUnitDir(arg5, 1)
      else
        SetUnitDir(arg5, 0)
      end
    elseif local1.x <= local1.x2 then
      SetUnitDir(arg5, 2)
    else
      SetUnitDir(arg5, 3)
    end
  end

  Fadeout(true, true, 0, 60)
  WaitFade()
  DeleteAllEnemy()
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  HideParty(1, true)
  HideParty(2, true)
  OnGameFlag(4000)
  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  if SearchUnitID(20, 58) ~= -1 then
    SetUnitDisp(SearchUnitID(20, 58), false)
  end
  local1.ZAKO1 = LoadUnit(19, 88)
  local1.ZAKO2 = LoadUnit(19, 88)
  local1.ZAKO3 = LoadUnit(19, 88)
  local1.ZAKO4 = LoadUnit(19, 88)
  local1.PEKO = LoadUnit(19, 61)
  SetUnitPos(local1.ZAKO1, 7.21, 0.5078, 5.32)
  SetUnitPos(local1.ZAKO2, 7.76, 0.5078, 5.72)
  SetUnitPos(local1.ZAKO3, 7.91, 0.5078, 5.32)
  SetUnitPos(local1.ZAKO4, 7.36, 0.5078, 5.72)
  SetUnitPos(local1.PEKO, 7.56, 0.5078, 5.52)
  local8(local1.ZAKO1, local1.PEKO)
  local8(local1.ZAKO2, local1.PEKO)
  local8(local1.ZAKO3, local1.PEKO)
  local8(local1.ZAKO4, local1.PEKO)
  RegistEnemyAnnihilationScript("/script/event/evt_0606.lbn")
  local1.RUCIFY = LoadUnit(2, 19)
  local1.LICIRU = LoadUnit(4, 1)
  SetUnitPos(local1.LICIRU, 7.02, 0.5078, 8.07)
  SetUnitPos(0, 7.46, 0.5078, 7.77)
  SetUnitPos(local1.RUCIFY, 7.13, 0.5078, 7.54)
  SetUnitDir(0, 2)
  SetUnitDir(local1.LICIRU, 2)
  SetUnitDir(local1.RUCIFY, 2)
  OnGameFlag(4015)
  LoadMesData("d0605.msg")
  EventCameraMode()
  SetCameraPos(7.36, 0.5078, 6.54)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  SetEventMoveSpeedRate(0, 0.4)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.4)
  SetEventMoveSpeedRate(local1.LICIRU, 0.4)
  StopBgm(180)
  Fadein(true, false, 60)
  MoveUnit(0, 0.2, 0, -0.5, true)
  MoveUnit(local1.LICIRU, 0.2, 0, -0.5, true)
  MoveUnit(local1.RUCIFY, 0.2, 0, -0.5, true)
  WaitFade()
  StartAutoEmotion(local1.RUCIFY, 0, 1)
  PlaySe(41)
  WaitMoveUnit(0)
  local8(0, local1.RUCIFY)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  MoveCamera(40, 7.56, 0.5078, 5.22)
  WaitMoveCamera()
  PlayBgm(15)
  StartAutoEmotion(local1.PEKO, 15, 5)
  WaitTime(0.5)
  JumpUnit(local1.ZAKO1, 0.5)
  PlaySe(89)
  local8(local1.PEKO, local1.ZAKO1)
  WaitTime(0.5)
  JumpUnit(local1.ZAKO2, 0.5)
  PlaySe(89)
  local8(local1.PEKO, local1.ZAKO2)
  WaitTime(0.5)
  JumpUnit(local1.ZAKO4, 0.5)
  PlaySe(89)
  local8(local1.PEKO, local1.ZAKO4)
  WaitTime(2)
  StartAutoEmotion(local1.ZAKO3, 25, 1, 110)
  WaitTime(0.5)
  MoveUnit(local1.ZAKO3, -0.1, 0, 0.1, true)
  WaitMoveUnit(local1.ZAKO3)
  WaitTime(0.5)
  local8(local1.PEKO, local1.ZAKO3)
  SetUnitMotion(local1.ZAKO3, 3)
  SetUnitFixMotionFlag(local1.ZAKO3, false)
  WaitTime(0.3)
  PlaySe(551)
  local1.frm = 10
  local1.x, local1.y, local1.z = GetUnitPos(local1.PEKO)
  local1.x01, local1.y, local1.z01 = GetUnitPos(local1.PEKO)
  local1.x01 = local1.x01 - 0.15
  local1.z01 = local1.z01 - 0.1
  while local1.frm > 0 do
    local1.r = (10 - local1.frm) / 10
    local1.x = local1.x + (local1.x01 - local1.x) * local1.r
    local1.z = local1.z + (local1.z01 - local1.z) * local1.r
    SetUnitPos(local1.PEKO, local1.x, local1.y, local1.z)
    local1.frm = local1.frm - VPF()
    Pass()
  end
  local1.frm = 10
  local1.x, local1.y, local1.z = GetUnitPos(local1.ZAKO3)
  local1.x01, local1.y, local1.z01 = GetUnitPos(local1.ZAKO3)
  local1.x01 = local1.x01 - 0.2
  local1.z01 = local1.z01 + 0.1
  while local1.frm > 0 do
    local1.r = (10 - local1.frm) / 10
    local1.x = local1.x + (local1.x01 - local1.x) * local1.r
    local1.z = local1.z + (local1.z01 - local1.z) * local1.r
    SetUnitPos(local1.ZAKO3, local1.x, local1.y, local1.z)
    local1.frm = local1.frm - VPF()
    Pass()
  end
  SetUnitDir(local1.PEKO, 2)
  WaitTime(0.3)
  local1.frm = 40
  local1.x, local1.y, local1.z = GetUnitPos(local1.PEKO)
  local1.x01, local1.y, local1.z01 = GetUnitPos(local1.PEKO)
  local1.x01 = local1.x01 + 0.1
  local1.z01 = local1.z01 - 2.5
  SetUnitMotion(local1.PEKO, 0)
  while local1.frm > 0 do
    local1.r = (40 - local1.frm) / 40
    local1.x = local1.x + (local1.x01 - local1.x) * local1.r
    local1.z = local1.z + (local1.z01 - local1.z) * local1.r
    SetUnitPos(local1.PEKO, local1.x, local1.y, local1.z)
    local1.frm = local1.frm - VPF()
    Pass()
  end
  local8(local1.ZAKO1, local1.PEKO)
  local8(local1.ZAKO2, local1.PEKO)
  local8(local1.ZAKO3, local1.PEKO)
  local8(local1.ZAKO4, local1.PEKO)
  WaitTime(0.5)
  SetUnitPos(local1.PEKO, 10, 0, 0)
  WaitTime(1)
  local2, local3, local4 = GetUnitPos(local1.ZAKO3)
  WaitTime(1)
  local8(local1.ZAKO1, local1.ZAKO3)
  local8(local1.ZAKO2, local1.ZAKO3)
  local8(local1.ZAKO4, local1.ZAKO3)
  WaitTime(1)
  StartAutoEmotion(local1.ZAKO3, 5, 1, 110)
  PlaySe(55)
  WaitTime(1.5)
  local8(local1.ZAKO3, local1.ZAKO2)
  WaitTime(0.5)
  local8(local1.ZAKO3, local1.ZAKO1)
  WaitTime(0.5)
  local8(local1.ZAKO3, local1.ZAKO4)
  MoveCamera(30, local2 - 0.3, local3 + 0.1, local4 + 0.2 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  StartAutoEmotion(local1.ZAKO1, 7, 1, 110)
  PlaySe(41)
  JumpUnit(local1.ZAKO1, 0.5)
  StartAutoEmotion(local1.ZAKO2, 7, 1, 110)
  PlaySe(41)
  JumpUnit(local1.ZAKO2, 0.5)
  StartAutoEmotion(local1.ZAKO4, 7, 1, 110)
  PlaySe(41)
  JumpUnit(local1.ZAKO4, 0.5)
  WaitTime(1.5)
  local2, local3, local4 = GetUnitPos(local1.ZAKO3)
  MoveCamera(20, local2, local3, local4 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  UnloadUnit(local1.PEKO)
  StartEmotion(local1.LICIRU, 5)
  StartAutoEmotion(local1.ZAKO3, 15, 2, 116)
  WaitTime(1.5)
  local2, local3, local4 = GetUnitPos(local1.LICIRU)
  MoveCamera(50, local2, local3, local4 - 0.1 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  EndEmotion(local1.LICIRU)
  local2, local3, local4 = GetMidpoint(0, local1.RUCIFY)
  MoveCamera(20, local2, local3, local4 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitMotion(local1.RUCIFY, 2)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  SetUnitMotion(local1.LICIRU, 2)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetMes(2)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.RUCIFY)
  HideParty(1, false)
  HideParty(2, false)
  if SearchUnitID(20, 58) ~= -1 then
    SetUnitDisp(SearchUnitID(20, 58), true)
  end
  UnloadMesData()
  SetFieldBgmNo(15)
  SetUnitDir(0, 4)
  PlacePartyNearHero()
  CharCameraMode(0)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  OnGameFlag(20)
  OffGameFlag(309)
  OffGameFlag(310)
  OffGameFlag(311)
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
