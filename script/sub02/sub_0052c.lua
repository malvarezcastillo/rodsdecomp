do
  local local1
  local1 = nil
  local local2 = {}
  SetBgmVolume(0, 120)
  Fadeout(true, true, 0, 60)
  WaitFade()
  DeleteAllEnemy()
  CharCameraMode(0)
  LoadMesData("s0052c.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1015-1029
    local2.a, local2.b, local2.c = GetUnitPos(unit1)
    local2.aa, local2.bb, local2.cc = GetUnitPos(unit2)
    local2.ra = (local2.a + local2.aa) / 2
    local2.rb = (local2.b + local2.bb) / 2
    local2.rc = (local2.c + local2.cc) / 2
    return local2.ra, local2.rb, local2.rc
  end

  local function JumpUnit(unit, height) -- lines 1031-1053
    local2.t = {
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
    local2.cnt = 1
    local2.py = 0
    local2.jx, local2.jy, local2.jz = GetUnitOffset(unit)
    while local2.cnt < 22 do
      local2.py = local2.py + local2.t[local2.cnt] * 0.5 * height
      SetUnitOffset(unit, local2.jx, local2.jy + local2.py, local2.jz)
      local2.cnt = local2.cnt + 1
      WaitFrame(1)
    end
  end

  HideParty(1, true)
  HideParty(2, true)
  local2.MASTER = LoadUnit(21, 97)
  RegistTalkInfoL("ガーベラ ", "Gabera　", "Gabera　", local2.MASTER)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  SetUnitDir(local2.MASTER, 1)
  SetUnitPos(local2.MASTER, -15.5264, 0.0078, 3.3003)
  x, y, z = GetUnitPos(local2.MASTER)
  SetUnitPos(0, x + 0.5, y, z + 0.2)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  SetUnitDir(local2.MASTER, 1)
  local2.LICIRU = LoadUnit(4, 1)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local2.LICIRU)
  x, y, z = GetUnitPos(0)
  SetUnitPos(local2.LICIRU, x - 0.2, y, z + 0.2)
  SetUnitDir(local2.LICIRU, 3)
  SetUnitDir(0, 3)
  OnGameFlag(4001)
  OnGameFlag(4000)
  local2.camera = GetCameraDist()
  ChangeCameraDist(120)
  EventCameraMode()
  x, y, z = GetMidpoint(0, local2.MASTER)
  SetCameraPos(x, y, z - 0.2)
  WaitTime(0.5)
  PlayBgm(5)
  SetFieldBgmNo(5)
  SetUnitMotion(0, 2)
  SetUnitMotion(local2.LICIRU, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitFixMotionFlag(local2.LICIRU, false)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(1)
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetUnitMotion(0, 1)
  SetUnitMotion(local2.LICIRU, 1)
  SetUnitFixMotionFlag(0, false)
  SetUnitFixMotionFlag(local2.LICIRU, false)
  WaitTime(1)
  StartAutoEmotion(local2.LICIRU, 2, 2)
  JumpUnit(local2.LICIRU, 0.5)
  JumpUnit(local2.LICIRU, 0.5)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  StartAutoEmotion(local2.LICIRU, 0, 1)
  PlaySe(41)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(1)
  SetMes(9)
  WaitTime(1)
  SetMes(10)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  StartAutoEmotion(local2.LICIRU, 5, 1)
  PlaySe(55)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  SetMes(14)
  WaitTime(0.5)
  StartAutoEmotion(local2.LICIRU, 2, 1)
  WaitTime(0.5)
  SetMes(15)
  WaitTime(0.5)
  SetMes(16)
  WaitTime(0.5)
  SetMes(17)
  WaitTime(0.5)
  StartAutoEmotion(local2.LICIRU, 5, 1)
  PlaySe(55)
  WaitTime(0.5)
  SetMes(18)
  WaitTime(0.5)
  SetMes(19)
  WaitTime(0.5)
  SetMes(20)
  WaitTime(1)
  SetMes(21)
  WaitTime(1)
  SetMes(22)
  WaitTime(0.5)
  SetMes(23)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local2.LICIRU, 1.2)
  MoveUnit(local2.LICIRU, 1.1, 0, 0.1, true)
  WaitTime(0.3)
  SetUnitDir(0, 1)
  WaitTime(0.5)
  SetMes(24)
  WaitTime(0.5)
  SetMes(25)
  WaitTime(0.5)
  SetMes(26)
  WaitTime(0.5)
  SetUnitDir(0, 3)
  SetMes(27)
  WaitTime(0.5)
  AddMoney(5000)
  PlaySe(32, 127)
  SetMes(32)
  WaitTime(0.5)
  SetMes(28)
  WaitTime(0.5)
  SetMes(29)
  WaitTime(0.5)
  SetMes(30)
  WaitTime(0.5)
  PlaySe(42)
  Fadeout(true, false, 1, 20)
  WaitFade()
  WaitTime(1)
  SetUnitPos(local2.MASTER, x - 10, y, z)
  Fadein(true, false, 20)
  WaitFade()
  WaitTime(0.5)
  x, y, z = GetUnitPos(0)
  MoveCamera(60, x, y, z + -0.25)
  WaitTime(0.5)
  StartAutoEmotion(0, 10, 1.5)
  WaitTime(2)
  SetMes(31)
  WaitTime(0.5)
  AddClearQuestCnt()
  AddGuildFame(100)
  Fadeout(true, false, 0, 60)
  WaitFade()
  HideParty(1, false)
  HideParty(2, false)
  UnloadUnit(local2.LICIRU)
  UnloadUnit(local2.MASTER)
  OnGameFlag(993)
  OnGameFlag(990)
  SetQuestID(-1)
  SetQuestTown(-1)
  OffGameFlag(4004)
  OffGameFlag(4001)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  UnloadMesData()
  CharCameraMode(0)
  ChangeCameraDist(local2.camera, 1)
  WaitCameraDist()
  Fadein(true, true, 60)
  WaitFade()
end
