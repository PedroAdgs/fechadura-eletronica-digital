library ieee;
use ieee.std_logic_1164.all;
use ieee.numeric_std.all;

entity fechadura is
    port (
        id, conf, thresh : in std_logic_vector(3 downto 0);
        par, valid_scan, btn_exit, door_closed, tamper : in std_logic;
        diff : out std_logic_vector(3 downto 0);
        carry, id_ok, e_par, auth, unlock, alarm, par_err : out std_logic;
        user_n : out std_logic_vector(7 downto 0);
        seg : out std_logic_vector(6 downto 0)
    );
end entity;

architecture combinacional of fechadura is
    signal soma : unsigned(4 downto 0);
    signal req : std_logic;
    signal bcd : std_logic_vector(6 downto 0);
begin
    e_par <= xor (id & par);
    par_err <= valid_scan and e_par;

    soma <= unsigned('0' & conf) + unsigned('0' & not thresh) + 1;
    diff <= std_logic_vector(soma(3 downto 0));
    carry <= soma(4);
    id_ok <= '1' when unsigned(id) > 0 and id(3) = '0' else '0';

    auth <= valid_scan and not e_par and id_ok and carry;
    req <= auth or btn_exit;
    unlock <= req and door_closed and not tamper;
    alarm <= tamper or not (req or door_closed);

    process(all)
    begin
        user_n <= (others => '1');
        if auth = '1' then
            user_n(to_integer(unsigned(id(2 downto 0)))) <= '0';
        end if;
    end process;

    with id select bcd <=
        "1111110" when x"0", "0110000" when x"1",
        "1101101" when x"2", "1111001" when x"3",
        "0110011" when x"4", "1011011" when x"5",
        "0011111" when x"6", "1110000" when x"7",
        "1111111" when x"8", "1110011" when x"9",
        "0000000" when others;
    seg <= bcd when valid_scan = '1' else (others => '0');
end architecture;
