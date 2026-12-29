local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -1000
MapInfo.Camera.Z0 = -1000
MapInfo.Camera.X1 = -8.450000000000001
MapInfo.Camera.Z1 = 1
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -8.4,
  Y0 = -2,
  Z0 = -4,
  X1 = -8.200000000000001,
  Y1 = 2,
  Z1 = -1,
  Action = 0,
  MapType = 18,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -11,
  Y0 = -2,
  Z0 = 1.1,
  X1 = -8,
  Y1 = 2,
  Z1 = 1.3,
  Action = 0,
  MapType = 18,
  MapNo = 4,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -3.55,
  Y = 0.0078,
  Z = -10.9497
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 3,
  Y = 1,
  Z = 3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -3.8000000000000003,
  Y = 0.0078,
  Z = 10.4
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(106) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre1800.lbn",
    X = -15.4285,
    Y = 0.0078,
    Z = -10.9749
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -11.9841,
  Y = 0.0078,
  Z = -11.0168
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -9.9248,
  Y = 0.0078,
  Z = -9.1455
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -9.6428,
  Y = 0.0078,
  Z = -5.9497
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -11.3347,
  Y = 0.0078,
  Z = -3.5059
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -9.782,
  Y = 0.0078,
  Z = -1.7651
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 10}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 8}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 4
MapInfo.PopTime = 4
SetFieldBgmNo(4)
MapInfo.SurroundEffect = {
  {
    EfcID = 150,
    EfcPosX = -10.96,
    EfcPosY = 0.38,
    EfcPosZ = 0.33,
    EnableFlag = -1
  },
  {
    EfcID = 150,
    EfcPosX = -9.96,
    EfcPosY = 0.38,
    EfcPosZ = 0.33,
    EnableFlag = -1
  }
}
MapInfo.EfcNum = 2
