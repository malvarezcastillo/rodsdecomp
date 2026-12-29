if CheckGameFlag(1923) == true then
  ChangeScript("/script/sub01/sub_0032b1.lbn")
  return
elseif CheckGameFlag(1923) == false then
  ChangeScript("/script/sub01/sub_0032b2.lbn")
  return
end
