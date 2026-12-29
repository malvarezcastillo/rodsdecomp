do
  local local1 = {}
  local1.x, local1.y, local1.z = 0

  local function MoveCameraToUnit(unit, duration) -- lines 995-997
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 999-1005
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.a = (local1.a + local1.aa) / 2
    local1.b = (local1.b + local1.bb) / 2
    local1.c = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveCameraBetween3(unit1, unit2, unit3, duration) -- lines 1007-1084
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.aaa, local1.bbb, local1.ccc = GetUnitPos(unit3)
    if local1.a > local1.aa then
      if local1.a > local1.aaa then
        local1.ax1 = local1.a
      else
        local1.ax1 = local1.aaa
      end
    elseif local1.aaa > local1.aa then
      local1.ax1 = local1.aaa
    else
      local1.ax1 = local1.aa
    end
    if local1.a < local1.aa then
      if local1.a < local1.aaa then
        local1.ax2 = local1.a
      else
        local1.ax2 = local1.aaa
      end
    elseif local1.aaa < local1.aa then
      local1.ax2 = local1.aaa
    else
      local1.ax2 = local1.aa
    end
    if local1.b > local1.bb then
      if local1.b > local1.bbb then
        local1.by1 = local1.b
      else
        local1.by1 = local1.bbb
      end
    elseif local1.bbb > local1.bb then
      local1.by1 = local1.bbb
    else
      local1.by1 = local1.bb
    end
    if local1.b < local1.bb then
      if local1.b < local1.bbb then
        local1.by2 = local1.b
      else
        local1.by2 = local1.bbb
      end
    elseif local1.bbb < local1.bb then
      local1.by2 = local1.bbb
    else
      local1.by2 = local1.bb
    end
    if local1.c > local1.cc then
      if local1.c > local1.ccc then
        local1.cz1 = local1.c
      else
        local1.cz1 = local1.ccc
      end
    elseif local1.ccc > local1.cc then
      local1.cz1 = local1.ccc
    else
      local1.cz1 = local1.cc
    end
    if local1.c < local1.cc then
      if local1.c < local1.ccc then
        local1.cz2 = local1.c
      else
        local1.cz2 = local1.ccc
      end
    elseif local1.ccc < local1.cc then
      local1.cz2 = local1.ccc
    else
      local1.cz2 = local1.cc
    end
    local1.a = (local1.ax1 + local1.ax2) / 2
    local1.b = (local1.by1 + local1.by2) / 2
    local1.c = (local1.cz1 + local1.cz2) / 2
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1085-1088
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function PlacePartyNearHero() -- lines 1090-1121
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

  local1.camera = GetCameraDist()
  local1.UNITHERO = SearchUnitID(0)
  local1.HEROINE = SearchUnitID(20, 66)
  local1.RUCIFY = SearchUnitID(2)
  local1.LICIRU = SearchUnitID(4)
  local1.VISERUK = SearchUnitID(3)
  local1.SUKIKYO = SearchUnitID(19, 79)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", local1.UNITHERO)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("枢機卿", "Cardinal　", "Cardinal　", local1.SUKIKYO, 95)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  SetUnitMotion(local1.UNITHERO, 1)
  SetUnitFixMotionFlag(local1.UNITHERO, false)
  SetUnitMotion(local1.LICIRU, 1)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  SetUnitMotion(local1.RUCIFY, 1)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  CharCameraMode(local1.VISERUK)
  OnGameFlag(4004)
  LoadMesData("d1101.msg")
  MoveUnit(local1.VISERUK, 0.2, 0, -1, true)
  SetUnitDir(local1.UNITHERO, 0)
  SetUnitDir(local1.RUCIFY, 1)
  SetUnitDir(local1.LICIRU, 0)
  WaitMoveUnit(local1.VISERUK)
  SetCameraToUnit(local1.VISERUK)
  MoveCameraBetween3(local1.RUCIFY, local1.LICIRU, local1.UNITHERO, 30)
  WaitMoveCamera()
  StartEmotion(local1.UNITHERO, 0, 96, true)
  StartEmotion(local1.RUCIFY, 0)
  StartEmotion(local1.LICIRU, 0)
  WaitTime(1)
  EndEmotion(local1.UNITHERO)
  EndEmotion(local1.RUCIFY)
  EndEmotion(local1.LICIRU)
  SetMes(0)
  WaitTime(0.5)
  StartEmotion(local1.LICIRU, 2)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(1)
  EndEmotion(local1.LICIRU)
  MoveCameraBetween3(local1.RUCIFY, local1.LICIRU, local1.VISERUK, 30)
  WaitMoveCamera()
  SetUnitDir(local1.VISERUK, 3)
  WaitTime(0.3)
  SetUnitDir(local1.VISERUK, 2)
  WaitTime(0.3)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(2)
  StartEmotion(local1.VISERUK, 10)
  WaitTime(1.5)
  EndEmotion(local1.VISERUK)
  WaitTime(0.5)
  SetMes(3)
  MoveCameraBetween3(local1.RUCIFY, local1.LICIRU, local1.UNITHERO, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(4)
  MoveCameraBetween3(local1.RUCIFY, local1.LICIRU, local1.VISERUK, 30)
  StartEmotion(local1.VISERUK, 10)
  WaitTime(0.5)
  EndEmotion(local1.VISERUK)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(45)
  WaitTime(0.5)
  SetMes(46)
  WaitTime(0.5)
  SetMes(47)
  WaitTime(0.5)
  SetMes(48)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(5)
  MoveCameraBetween3(local1.RUCIFY, local1.LICIRU, local1.UNITHERO, 30)
  StartEmotion(local1.UNITHERO, 0, 96, true)
  StartEmotion(local1.RUCIFY, 0)
  StartEmotion(local1.LICIRU, 0)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  WaitMoveCamera()
  EndEmotion(local1.UNITHERO)
  EndEmotion(local1.RUCIFY)
  EndEmotion(local1.LICIRU)
  MoveCamera(60, 0, 1.0079, -2.35)
  WaitMoveCamera()
  StartEmotion(local1.SUKIKYO, 10)
  WaitTime(1.5)
  EndEmotion(local1.SUKIKYO)
  WaitTime(1)
  MoveCameraBetween3(local1.RUCIFY, local1.LICIRU, local1.UNITHERO, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(9)
  MoveCameraBetween3(local1.RUCIFY, local1.LICIRU, local1.VISERUK, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  SetMes(12)
  StopBgm(120)
  StartEmotion(local1.VISERUK, 10)
  WaitTime(1.5)
  EndEmotion(local1.VISERUK)
  WaitTime(0.5)
  PlayBgm(12, 0)
  SetBgmVolume(127, 120)
  SetMes(13)
  WaitTime(0.5)
  SetMes(14)
  WaitTime(0.5)
  SetMes(15)
  MoveCameraBetween3(local1.RUCIFY, local1.LICIRU, local1.UNITHERO, 30)
  StartEmotion(local1.RUCIFY, 10)
  WaitTime(1.5)
  EndEmotion(local1.RUCIFY)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(16)
  MoveCamera(60, 0, 1.0079, -2.35)
  WaitMoveCamera()
  StartEmotion(local1.SUKIKYO, 10)
  WaitTime(1.5)
  EndEmotion(local1.SUKIKYO)
  WaitTime(0.5)
  SetMes(17)
  WaitTime(0.5)
  SetMes(18)
  WaitTime(0.5)
  StartEmotion(local1.SUKIKYO, 10)
  WaitTime(1)
  SetMes(49)
  EndEmotion(local1.SUKIKYO)
  WaitTime(0.5)
  MoveCameraBetween3(local1.VISERUK, local1.LICIRU, local1.RUCIFY, 30)
  SetUnitDir(local1.UNITHERO, 3)
  SetUnitDir(local1.RUCIFY, 2)
  SetUnitDir(local1.LICIRU, 3)
  WaitMoveCamera()
  StartEmotion(local1.LICIRU, 0, 96, true)
  WaitTime(0.5)
  SetMes(19)
  EndEmotion(local1.LICIRU)
  StartEmotion(local1.VISERUK, 10)
  WaitTime(1.5)
  EndEmotion(local1.VISERUK)
  SetUnitDir(local1.UNITHERO, 0)
  SetUnitDir(local1.RUCIFY, 1)
  SetUnitDir(local1.LICIRU, 0)
  WaitTime(0.5)
  SetMes(20)
  WaitTime(0.5)
  SetMes(21)
  WaitTime(0.5)
  StartEmotion(local1.RUCIFY, 0, 96, true)
  WaitTime(1)
  EndEmotion(local1.RUCIFY)
  SetMes(22)
  WaitTime(0.5)
  SetMes(23)
  WaitTime(0.5)
  SetMes(24)
  MoveCameraBetween3(local1.RUCIFY, local1.LICIRU, local1.UNITHERO, 30)
  WaitMoveCamera()
  StartEmotion(local1.UNITHERO, 10)
  WaitTime(1.5)
  EndEmotion(local1.UNITHERO)
  WaitTime(0.5)
  SetMes(25)
  MoveCameraToUnit(local1.SUKIKYO, 30)
  WaitMoveCamera()
  WaitTime(1)
  CharCameraMode(local1.SUKIKYO)
  MoveUnit(local1.SUKIKYO, 0.15, 0, 0.8, true)
  MoveUnit(local1.RUCIFY, -0.25, 0, 0.1, true)
  SetUnitDir(local1.UNITHERO, 2)
  SetUnitDir(local1.LICIRU, 3)
  WaitMoveUnit(local1.SUKIKYO)
  SetUnitDir(local1.RUCIFY, 2)
  SetUnitDir(local1.SUKIKYO, 0)
  WaitTime(0.5)
  SetMes(26)
  WaitTime(0.5)
  SetMes(50)
  WaitTime(0.5)
  SetMes(51)
  StopBgm(120)
  WaitTime(0.5)
  SetMes(28)
  SetCameraToUnit(local1.SUKIKYO)
  MoveCameraToUnit(local1.UNITHERO, 30)
  WaitMoveCamera()
  CharCameraMode(local1.UNITHERO)
  MoveUnit(local1.UNITHERO, 0.05, 0, -0.25, true)
  WaitMoveUnit(local1.UNITHERO)
  SetCameraToUnit(local1.UNITHERO)
  MoveCameraBetween(local1.UNITHERO, local1.SUKIKYO, 30)
  WaitMoveCamera()
  PlayBgm(21, 0)
  SetBgmVolume(127, 180)
  WaitTime(0.5)
  SetMes(29)
  WaitTime(0.5)
  SetMes(30)
  StartEmotion(local1.UNITHERO, 10)
  WaitTime(1.5)
  EndEmotion(local1.UNITHERO)
  WaitTime(0.5)
  SetMes(32)
  WaitTime(0.5)
  SetMes(34)
  MoveUnit(local1.UNITHERO, 0.05, 0, -0.25, true)
  WaitMoveUnit(local1.UNITHERO)
  SetUnitMotion(local1.UNITHERO, 2)
  SetUnitFixMotionFlag(local1.UNITHERO, false)
  WaitTime(0.5)
  SetMes(36)
  MoveUnit(local1.SUKIKYO, -0.05, 0, 0.15, true)
  WaitMoveUnit(local1.SUKIKYO)
  MoveCameraBetween(local1.UNITHERO, local1.SUKIKYO, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(37)
  WaitTime(0.5)
  SetMes(38)
  SetUnitMotion(local1.SUKIKYO, 16)
  StopBgm(180)
  local1.x1, local1.y1, local1.z1 = GetUnitPos(local1.SUKIKYO)
  local1.EFF1 = CreateEffect(local1.x1, local1.y1, local1.z1, 2, 237, false, 1.5)
  PlaySe(541)
  WaitTime(1)
  Fadeout(true, false, 1, 5)
  WaitFade()
  local1.EFF1 = CreateEffect(local1.x1, local1.y1, local1.z1, 2, 88, false, 1.5)
  PlayBgm(27)
  SetUnitFixMotionFlag(local1.SUKIKYO, false)
  SetFieldBgmNo(27)
  Fadein(true, false, 5)
  WaitFade()
  PlaySe(562)
  WaitTime(0.2)
  local1.EFF1 = CreateEffect(local1.x1, local1.y1, local1.z1, 2, 88, false, 1.5)
  SetUnitMotion(local1.UNITHERO, 7)
  SetUnitFixMotionFlag(local1.UNITHERO, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.UNITHERO)
  local1.cnt = 36
  while local1.cnt > 0 do
    local1.x = local1.x - 0.005
    local1.z = local1.z + 0.015
    SetUnitPos(local1.UNITHERO, local1.x, local1.y, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetUnitMotion(local1.UNITHERO, 1)
  SetUnitFixMotionFlag(local1.UNITHERO, false)
  WaitTime(0.2)
  MoveCameraBetween3(local1.RUCIFY, local1.LICIRU, local1.UNITHERO, 20)
  WaitMoveCamera()
  StartEmotion(local1.UNITHERO, 10)
  WaitTime(1.5)
  EndEmotion(local1.UNITHERO)
  SetUnitMotion(local1.UNITHERO, 2)
  SetUnitFixMotionFlag(local1.UNITHERO, false)
  WaitTime(0.5)
  SetMes(39)
  MoveUnit(local1.RUCIFY, 0.1, 0, -0.1, true)
  WaitMoveUnit(local1.RUCIFY)
  SetUnitMotion(local1.RUCIFY, 2)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  WaitTime(0.5)
  SetMes(40)
  MoveUnit(local1.LICIRU, -0.05, 0, -0.3, true)
  WaitMoveUnit(local1.LICIRU)
  SetUnitMotion(local1.LICIRU, 2)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  WaitTime(0.5)
  SetMes(41)
  MoveUnit(local1.VISERUK, 0, 0, -0.2, true)
  WaitMoveUnit(local1.VISERUK)
  SetUnitMotion(local1.VISERUK, 2)
  SetUnitFixMotionFlag(local1.VISERUK, false)
  WaitTime(0.5)
  SetMes(42)
  WaitTime(0.5)
  SetMes(43)
  WaitTime(0.5)
  SetMes(44)
  Fadeout(true, false, 0, 30)
  WaitFade()
  DeleteEffect(local1.EFF1)
  UnloadMesData()
  ChangeCameraDist(GetWorkValue(0), 1)
  WaitCameraDist()
  GuildPartyIn(3)
  UnloadUnit(local1.SUKIKYO)
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.VISERUK)
  UnloadUnit(local1.HEROINE)
  HideParty(0, false)
  HideParty(1, false)
  HideParty(2, false)
  GuildMenu(2)
  Fadeout(true, false, 0, 1)
  WaitFade()
  HideParty(0, false)
  HideParty(1, false)
  HideParty(2, false)
  CharCameraMode(0)
  SetFieldBgmNo(27)
  ChangeMap(73, 1, 0)
  local1.SUKIKYO = LoadUnit(19, 79)
  SetUnitPos(local1.SUKIKYO, 0, 0.5078, -1.5)
  SetUnitScriptFile(local1.SUKIKYO, "/script/event/evt_1102.lbn")
  local1.x, local1.y, local1.z = GetUnitPos(local1.SUKIKYO)
  SetUnitPos(0, local1.x - 0.7, local1.y, local1.z + 0.7)
  SetUnitDir(0, 2)
  OnGameFlag(335)
  PlacePartyNearHero()
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
