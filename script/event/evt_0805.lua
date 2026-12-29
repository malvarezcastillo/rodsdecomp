do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 993-1029
    Pass()
    local1.PT1 = GetChrType(1)
    local1.PT2 = GetChrType(2)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.dir = GetUnitDir(0)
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
      SetUnitDir(1, GetUnitDir(0))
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
      SetUnitDir(2, GetUnitDir(0))
    end
  end

  local1.x, local1.y, local1.z = 0

  local function JumpUnit(unit, height) -- lines 1037-1059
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

  local function MoveCameraToUnit(unit, duration) -- lines 1063-1067
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1071-1083
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function MoveCameraBetween3(unit1, unit2, unit3, duration) -- lines 1087-1241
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
    local1.ra = (local1.ax1 + local1.ax2) / 2
    local1.rb = (local1.by1 + local1.by2) / 2
    local1.rc = (local1.cz1 + local1.cz2) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1245-1251
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  Fadeout(true, true, 0, 60)
  WaitFade()
  OnGameFlag(4001)
  OnGameFlag(4000)
  SetWorkValue(0, GetCameraDist())
  ChangeCameraDist(130)
  DeleteAllEnemy()
  LoadMesData("d0805.msg")
  HideParty(0, false)
  HideParty(1, true)
  HideParty(2, true)
  local1.VISERUK = LoadUnit(3, 1)
  local1.RUCIFY = LoadUnit(2, 1)
  local1.LICIRU = LoadUnit(4, 19)
  SetUnitPos(0, 0.6, 0.5081, -10.7)
  SetUnitPos(local1.VISERUK, 1.2, 0.5081, -10.2)
  SetUnitPos(local1.LICIRU, 0.9, 0.5081, -10.6)
  SetUnitPos(local1.RUCIFY, -0.67, 0.5081, -9.75)
  SetUnitDir(0, 0)
  SetUnitDir(local1.VISERUK, 3)
  SetUnitDir(local1.LICIRU, 0)
  SetUnitDir(local1.RUCIFY, 2)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  EventCameraMode()
  MoveCameraBetween3(0, local1.LICIRU, local1.VISERUK, 5)
  CharCameraMode(local1.RUCIFY)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  MoveUnit(local1.RUCIFY, 1, 0, -0.5, true)
  WaitMoveUnit(local1.RUCIFY)
  SetCameraToUnit(local1.RUCIFY)
  MoveCameraBetween3(0, local1.LICIRU, local1.RUCIFY, 30)
  WaitMoveCamera()
  StartAutoEmotion(0, 0, 1)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  StartAutoEmotion(local1.LICIRU, 10, 1.5)
  WaitTime(1)
  SetMes(3)
  StartAutoEmotion(local1.RUCIFY, 10, 1.5)
  WaitTime(1)
  SetMes(4)
  StartEmotion(0, 10)
  WaitTime(1.5)
  EndEmotion(0)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  MoveUnit(local1.RUCIFY, 0.1, 0, -0.1, true)
  WaitMoveUnit(local1.RUCIFY)
  SetUnitMotion(local1.RUCIFY, 2)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  WaitTime(0.5)
  SetMes(7)
  StartEmotion(0, 10)
  WaitTime(1)
  SetMes(8)
  EndEmotion(0)
  SetUnitMotion(local1.RUCIFY, 1)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  StartAutoEmotion(local1.RUCIFY, 5, 1)
  WaitTime(1)
  MoveCameraToUnit(local1.VISERUK, 40)
  WaitMoveCamera()
  CharCameraMode(local1.VISERUK)
  MoveUnit(local1.VISERUK, -0.2, 0, -0.05, true)
  WaitMoveUnit(local1.VISERUK)
  WaitTime(0.5)
  SetMes(9)
  SetCameraToUnit(local1.VISERUK)
  MoveCameraBetween3(0, local1.VISERUK, local1.RUCIFY, 30)
  SetUnitDir(local1.RUCIFY, 1)
  SetUnitDir(0, 1)
  WaitMoveCamera()
  StartAutoEmotion(local1.RUCIFY, 1, 1)
  WaitTime(1)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  SetUnitDir(local1.RUCIFY, 2)
  SetMes(13)
  WaitTime(0.5)
  MoveUnit(local1.VISERUK, -3, 0, 1.5, true)
  WaitTime(0.5)
  MoveUnit(local1.RUCIFY, -3, 0, 1.5, true)
  WaitTime(0.5)
  MoveUnit(local1.LICIRU, -3, 0, 1.5, true)
  WaitTime(0.5)
  MoveUnit(0, -0.5, 0, 0.25, true)
  WaitMoveUnit(0)
  WaitTime(0.5)
  MoveCameraToUnit(0, 60)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitDir(0, 1)
  StartEmotion(0, 10)
  WaitTime(1.5)
  EndEmotion(0)
  PlaySe(42)
  Fadeout(true, false, 1, 60)
  WaitFade()
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.VISERUK)
  UnloadUnit(local1.RUCIFY)
  GuildPartyIn(2)
  SetGameProgress(803)
  UnloadMesData()
  CharCameraMode(0)
  OffGameFlag(4004)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  ChangeScript("/script/event/evt_0806.lbn")
  return
end
